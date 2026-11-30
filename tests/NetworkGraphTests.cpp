#include "Engine/NetworkGraph/NodeLink.h"
#include "Engine/NetworkGraph/NetworkGraph.h"
#include "Engine/NetworkGraph/Unit.h"
#include <catch2/catch_test_macros.hpp>
#include <unordered_map>
#include <vector>

using namespace enzo;

namespace {
bool contains(const std::vector<nt::Unit>& units, const nt::Unit& target)
{
    for (const nt::Unit& unit : units)
        if (unit == target) return true;
    return false;
}

// A node link from one node's first output into another node's given input.
nt::NodeLink wire(nt::NodeId source, nt::NodeId target, unsigned int targetInput = 0)
{
    return nt::NodeLink{source, 0, target, targetInput};
}
} // namespace

TEST_CASE("Units with the same fields compare equal")
{
    nt::Unit first{7, "translate", 1};
    nt::Unit second{7, "translate", 1};
    REQUIRE(first == second);
}

TEST_CASE("Units differing in any field compare unequal")
{
    nt::Unit base{7, "translate", 1};
    REQUIRE_FALSE(base == nt::Unit{8, "translate", 1});
    REQUIRE_FALSE(base == nt::Unit{7, "scale", 1});
    REQUIRE_FALSE(base == nt::Unit{7, "translate", 0});
}

TEST_CASE("A unit knows whether it is a node or a parameter")
{
    nt::Unit node{7};
    nt::Unit parameter{7, "scale", 0};

    REQUIRE(node.isNode());
    REQUIRE_FALSE(node.isParameter());
    REQUIRE(parameter.isParameter());
    REQUIRE_FALSE(parameter.isNode());
}

TEST_CASE("A unit keys an unordered map")
{
    std::unordered_map<nt::Unit, int> values;
    values[{7, "translate", 1}] = 42;

    // The same unit reads back the stored value.
    REQUIRE(values.at({7, "translate", 1}) == 42);

    // A different component is a distinct key.
    REQUIRE(values.find({7, "translate", 0}) == values.end());
}

TEST_CASE("Disconnecting drops the node link")
{
    nt::NetworkGraph graph;
    graph.connect(wire(1, 2));
    graph.disconnect(wire(1, 2));

    REQUIRE(graph.getInputs(2).empty());
    REQUIRE(graph.getOutputs(1).empty());
}

TEST_CASE("A node's inputs come back ordered by input index")
{
    nt::NetworkGraph graph;
    graph.connect(wire(5, 9, 1));
    graph.connect(wire(6, 9, 0));

    std::vector<nt::NodeLink> inputs = graph.getInputs(9);
    REQUIRE(inputs.size() == 2);
    REQUIRE(inputs[0].targetInput == 0);
    REQUIRE(inputs[0].sourceNode == 6);
    REQUIRE(inputs[1].targetInput == 1);
    REQUIRE(inputs[1].sourceNode == 5);
}

TEST_CASE("A node's outputs list every node link leaving it")
{
    nt::NetworkGraph graph;
    graph.connect(wire(1, 2));
    graph.connect(wire(1, 3));

    REQUIRE(graph.getOutputs(1).size() == 2);
}

TEST_CASE("Two node links between the same pair survive removing one")
{
    // Node 1 feeds node 2 through two separate inputs.
    nt::NetworkGraph graph;
    graph.connect(wire(1, 2, 0));
    graph.connect(wire(1, 2, 1));

    graph.disconnect(wire(1, 2, 0));

    // The second node link still feeds node 2.
    std::vector<nt::NodeLink> inputs = graph.getInputs(2);
    REQUIRE(inputs.size() == 1);
    REQUIRE(inputs[0] == wire(1, 2, 1));
}

TEST_CASE("Dependents reach every node downstream of a change")
{
    nt::NetworkGraph graph;
    graph.connect(wire(1, 2));
    graph.connect(wire(2, 3));

    std::vector<nt::Unit> stale = graph.getDependents(nt::Unit{1});
    REQUIRE(contains(stale, nt::Unit{2}));
    REQUIRE(contains(stale, nt::Unit{3}));
}

TEST_CASE("Removing a node forgets its edges")
{
    nt::NetworkGraph graph;
    graph.connect(wire(1, 2));
    graph.connect(wire(2, 3));
    graph.removeNode(2);

    // Node 2 no longer sits between 1 and 3.
    REQUIRE(graph.getInputs(3).empty());
    REQUIRE(graph.getDependents(nt::Unit{1}).empty());
}
