#include "Engine/NetworkGraph/NetworkGraph.h"
#include <algorithm>

namespace enzo::nt {

void NetworkGraph::connect(const NodeLink& nodeLink)
{
    byTarget_[nodeLink.targetNode].push_back(nodeLink);
    bySource_[nodeLink.sourceNode].push_back(nodeLink);
}

void NetworkGraph::disconnect(const NodeLink& nodeLink)
{
    eraseNodeLink_(byTarget_, nodeLink.targetNode, nodeLink);
    eraseNodeLink_(bySource_, nodeLink.sourceNode, nodeLink);
}

void NetworkGraph::eraseNodeLink_(NodeLinkMap& side, NodeId key, const NodeLink& nodeLink)
{
    auto entry = side.find(key);
    if (entry == side.end()) return;

    std::vector<NodeLink>& nodeLinks = entry->second;
    for (auto it = nodeLinks.begin(); it != nodeLinks.end(); ++it)
    {
        if (*it == nodeLink)
        {
            nodeLinks.erase(it);
            break;
        }
    }

    if (nodeLinks.empty()) side.erase(entry);
}

namespace {
bool orderByInputIndex(const NodeLink& first, const NodeLink& second)
{
    return first.targetInput < second.targetInput;
}
} // namespace

std::vector<NodeLink> NetworkGraph::getInputs(NodeId target) const
{
    auto entry = byTarget_.find(target);
    if (entry == byTarget_.end()) return {};

    std::vector<NodeLink> inputs = entry->second;
    std::sort(inputs.begin(), inputs.end(), orderByInputIndex);
    return inputs;
}

std::optional<NodeLink>
NetworkGraph::getInputNodeLink(NodeId target, unsigned int inputIndex) const
{
    auto entry = byTarget_.find(target);
    if (entry == byTarget_.end()) return std::nullopt;

    for (const NodeLink& nodeLink : entry->second)
        if (nodeLink.targetInput == inputIndex) return nodeLink;

    return std::nullopt;
}

std::vector<NodeLink> NetworkGraph::getOutputs(NodeId source) const
{
    auto entry = bySource_.find(source);
    if (entry == bySource_.end()) return {};
    return entry->second;
}

std::vector<NodeLink> NetworkGraph::getNodeLinks() const
{
    std::vector<NodeLink> nodeLinks;
    for (const auto& [source, outgoing] : bySource_)
        nodeLinks.insert(nodeLinks.end(), outgoing.begin(), outgoing.end());
    return nodeLinks;
}

void NetworkGraph::removeNode(NodeId nodeId)
{
    eraseNodeLinksTouching_(byTarget_, nodeId);
    eraseNodeLinksTouching_(bySource_, nodeId);
}

void NetworkGraph::eraseNodeLinksTouching_(NodeLinkMap& side, NodeId nodeId)
{
    for (auto entry = side.begin(); entry != side.end();)
    {
        // Drop the whole list when it belongs to the node
        if (entry->first == nodeId)
        {
            entry = side.erase(entry);
            continue;
        }

        // Otherwise keep only the node links that do not name the node
        std::vector<NodeLink> kept;
        for (const NodeLink& nodeLink : entry->second)
            if (nodeLink.sourceNode != nodeId && nodeLink.targetNode != nodeId)
                kept.push_back(nodeLink);

        if (kept.empty())
        {
            entry = side.erase(entry);
        }
        else
        {
            entry->second = std::move(kept);
            ++entry;
        }
    }
}

void NetworkGraph::clear()
{
    byTarget_.clear();
    bySource_.clear();
}

std::vector<Unit> NetworkGraph::getDependents(const Unit& changed) const
{
    std::vector<Unit> dependents;
    std::unordered_set<Unit> seen;
    seen.insert(changed);

    std::vector<Unit> pending;
    pending.push_back(changed);

    while (!pending.empty())
    {
        Unit unit = pending.back();
        pending.pop_back();

        auto outputs = bySource_.find(unit.nodeId);
        if (outputs != bySource_.end())
            for (const NodeLink& nodeLink : outputs->second)
                addDependent_(Unit{nodeLink.targetNode}, dependents, seen, pending);
    }
    return dependents;
}

void NetworkGraph::addDependent_(
    const Unit& unit,
    std::vector<Unit>& dependents,
    std::unordered_set<Unit>& seen,
    std::vector<Unit>& pending
)
{
    if (seen.count(unit)) return;

    seen.insert(unit);
    dependents.push_back(unit);
    pending.push_back(unit);
}

} // namespace enzo::nt
