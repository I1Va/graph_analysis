#include "passes/Passes.h"

#include <cstddef>
#include <unordered_map>

namespace passes::analysis {
namespace {

struct TreePosition {
    Node parent;
    std::size_t depth;
};

Node common_ancestor(Node left, Node right,
                     const std::unordered_map<Node, TreePosition>& positions) {
    while (left != right) {
        const auto& left_position = positions.at(left);
        const auto& right_position = positions.at(right);
        if (left_position.depth > right_position.depth) {
            left = left_position.parent;
        } else {
            right = right_position.parent;
        }
    }
    return left;
}

Adjacency build_tree(const Adjacency& predecessors, const TopologicalOrder& order) {
    Adjacency tree;
    std::unordered_map<Node, TreePosition> positions;
    tree.reserve(order.size());
    positions.reserve(order.size());

    const Node root = order.front();
    tree.try_emplace(root);
    positions.emplace(root, TreePosition{root, 0});

    for (std::size_t pos = 1; pos < order.size(); ++pos) {
        const Node node = order[pos];
        const auto& incoming = predecessors.at(node);
        Node dominator = incoming.front();

        // All predecessors already have a place in the tree.
        for (std::size_t i = 1; i < incoming.size(); ++i) {
            dominator = common_ancestor(dominator, incoming[i], positions);
        }

        positions.emplace(node, TreePosition{dominator, positions.at(dominator).depth + 1});
        tree.try_emplace(node);
        tree.at(dominator).push_back(node);
    }

    return tree;
}

}  // namespace

Adjacency dominator_tree(const Graph& graph, const TopologicalOrder& order) {
    return build_tree(graph.predecessors(), order);
}

Adjacency postdominator_tree(const Graph& graph, const TopologicalOrder& order) {
    const TopologicalOrder reverse_order(order.rbegin(), order.rend());
    return build_tree(graph.successors(), reverse_order);
}

}  // namespace passes::analysis
