#include "passes/Passes.h"

#include <algorithm>
#include <cstddef>
#include <unordered_set>
#include <vector>

namespace passes::analysis {
namespace {

struct Frame {
    Node node;
    std::size_t next_successor = 0;
};

}  // namespace

TopologicalOrder topological_sort(const Graph& graph) {
    const auto& successors = graph.successors();
    std::unordered_set<Node> visited;
    std::vector<Frame> stack;
    TopologicalOrder order;
    visited.reserve(graph.size());
    order.reserve(graph.size());

    for (const auto& [root, outgoing] : successors) {
        if (!visited.insert(root).second) {
            continue;
        }
        stack.push_back({root});

        while (!stack.empty()) {
            auto& frame = stack.back();
            const auto& neighbors = successors.at(frame.node);
            if (frame.next_successor == neighbors.size()) {
                order.push_back(frame.node);
                stack.pop_back();
                continue;
            }

            const Node next = neighbors[frame.next_successor++];
            if (visited.insert(next).second) {
                stack.push_back({next});
            }
        }
    }

    // On a DAG, each vertex finishes after all of its successors.
    std::reverse(order.begin(), order.end());
    return order;
}

}  // namespace passes::analysis
