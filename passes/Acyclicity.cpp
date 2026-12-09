#include "passes/Passes.h"

#include <cstddef>
#include <unordered_map>
#include <vector>

namespace passes::analysis {
namespace {

enum class VisitState { Active, Finished };

struct Frame {
    Node node;
    std::size_t next_successor = 0;
};

}  // namespace

bool is_acyclic(const Graph& graph) { // non recursive dfs
    std::unordered_map<Node, VisitState> visited;
    std::vector<Frame> stack;
    const auto& successors = graph.successors();

    for (const auto& [root, outgoing] : successors) {
        if (!visited.try_emplace(root, VisitState::Active).second) {
            continue;
        }
        stack.push_back({root});

        while (!stack.empty()) {
            auto& frame = stack.back();
            const auto& neighbors = successors.at(frame.node);
            if (frame.next_successor == neighbors.size()) {
                visited.at(frame.node) = VisitState::Finished;
                stack.pop_back();
                continue;
            }

            const Node next = neighbors[frame.next_successor++];
            const auto [it, first_visit] = visited.try_emplace(next, VisitState::Active);
            if (first_visit) {
                stack.push_back({next});
            } else if (it->second == VisitState::Active) {
                return false;
            }
        }
    }

    return true;
}

}  // namespace passes::analysis
