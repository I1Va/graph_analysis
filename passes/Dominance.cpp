#include "passes/Passes.h"

#include <cstddef>
#include <unordered_map>
#include <utility>
#include <vector>

namespace passes::analysis {
namespace {

struct TreePosition {
    std::size_t depth;
    std::vector<Node> ancestors;  // Entry k is the ancestor 2^k steps up.
};

Node common_ancestor(Node left, Node right,
                     const std::unordered_map<Node, TreePosition>& positions) {
    if (positions.at(left).depth < positions.at(right).depth) {
        std::swap(left, right);
    }

    auto distance = positions.at(left).depth - positions.at(right).depth;
    for (std::size_t level = 0; distance != 0; ++level, distance >>= 1) {
        if ((distance & 1) != 0) {
            left = positions.at(left).ancestors[level];
        }
    }
    if (left == right) {
        return left;
    }

    // Lift both nodes as far as possible while their ancestors are distinct.
    for (std::size_t level = positions.at(left).ancestors.size(); level > 0; --level) {
        const Node left_ancestor = positions.at(left).ancestors[level - 1];
        const Node right_ancestor = positions.at(right).ancestors[level - 1];
        if (left_ancestor != right_ancestor) {
            left = left_ancestor;
            right = right_ancestor;
        }
    }
    return positions.at(left).ancestors.front();
}

Adjacency build_tree(const Adjacency& predecessors, const TopologicalOrder& order) {
    Adjacency tree;
    std::unordered_map<Node, TreePosition> positions;
    tree.reserve(order.size());
    positions.reserve(order.size());

    std::size_t levels = 1;
    for (std::size_t max_depth = order.size() - 1; max_depth > 1; max_depth >>= 1) {
        ++levels;
    }

    const Node root = order.front();
    tree.try_emplace(root);
    positions.emplace(root, TreePosition{0, std::vector<Node>(levels, root)});

    for (std::size_t pos = 1; pos < order.size(); ++pos) {
        const Node node = order[pos];
        const auto& incoming = predecessors.at(node);
        Node dominator = incoming.front();

        // All predecessors already have a place in the tree.
        for (std::size_t i = 1; i < incoming.size(); ++i) {
            dominator = common_ancestor(dominator, incoming[i], positions);
        }

        std::vector<Node> ancestors;
        ancestors.reserve(levels);
        ancestors.push_back(dominator);
        for (std::size_t level = 1; level < levels; ++level) {
            const Node halfway = ancestors[level - 1];
            ancestors.push_back(positions.at(halfway).ancestors[level - 1]);
        }

        positions.emplace(node, TreePosition{positions.at(dominator).depth + 1, std::move(ancestors)});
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
