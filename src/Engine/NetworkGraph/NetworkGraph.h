#pragma once
#include "Engine/Core/Types.h"
#include "Engine/NetworkGraph/NodeLink.h"
#include "Engine/NetworkGraph/Unit.h"
#include <optional>
#include <unordered_map>
#include <unordered_set>
#include <vector>

namespace enzo::nt {

/**
 * @brief The single owner of the network's wiring.
 *
 * Node links are the physical wires between nodes. Each points from the node
 * that is read to the node that reads it, so the dependents of a node are
 * everything downstream of it.
 */
class NetworkGraph
{
  public:
    /// @brief Records a node link between two nodes.
    void connect(const NodeLink& nodeLink);

    /// @brief Removes a node link between two nodes.
    void disconnect(const NodeLink& nodeLink);

    /// @brief Returns the node links feeding @p target, ordered by input index.
    std::vector<NodeLink> getInputs(NodeId target) const;

    /// @brief Returns the node link on one input of @p target, if any.
    /// @note An input holds at most one node link.
    std::optional<NodeLink> getInputNodeLink(NodeId target, unsigned int inputIndex) const;

    /// @brief Returns the node links leaving @p source.
    std::vector<NodeLink> getOutputs(NodeId source) const;

    /// @brief Returns every node link in the graph, in no particular order.
    std::vector<NodeLink> getNodeLinks() const;

    /// @brief Removes every node link touching the node.
    void removeNode(NodeId nodeId);

    /// @brief Empties the graph.
    void clear();

    /// @brief Returns every node downstream of @p changed, directly or through
    /// a chain.
    std::vector<Unit> getDependents(const Unit& changed) const;

  private:
    using NodeLinkMap = std::unordered_map<NodeId, std::vector<NodeLink>>;

    /// @brief Erases one matching node link from a single node's list.
    static void eraseNodeLink_(NodeLinkMap& side, NodeId key, const NodeLink& nodeLink);

    /// @brief Drops every node link that names the node, on a single side.
    static void eraseNodeLinksTouching_(NodeLinkMap& side, NodeId nodeId);

    /// @brief Records @p unit as a dependent unless it was already reached.
    static void addDependent_(
        const Unit& unit,
        std::vector<Unit>& dependents,
        std::unordered_set<Unit>& seen,
        std::vector<Unit>& pending
    );

    // Input node links keyed by the downstream node.
    NodeLinkMap byTarget_;
    // Output node links keyed by the upstream node.
    NodeLinkMap bySource_;
};

} // namespace enzo::nt
