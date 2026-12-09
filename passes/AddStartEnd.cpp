#include "passes/Passes.h"

namespace passes::modification {

Graph add_start_and_end(Graph graph) {
    const Node start = Boundary::Start;
    const Node end = Boundary::End;
    const bool empty = graph.size() == 0;
    graph.add_node(start);
    graph.add_node(end);

    if (empty) {
        graph.add_edge(start, end);
        return graph;
    }
    for (const auto& [node, outgoing] : graph.successors()) {
        if (node == start || node == end) {
            continue;
        }
        if (graph.predecessors().at(node).empty()) {
            graph.add_edge(start, node);
        }
        if (outgoing.empty()) {
            graph.add_edge(node, end);
        }
    }
    return graph;
}

}  // namespace passes::modification
