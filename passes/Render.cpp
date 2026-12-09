#include "passes/Passes.h"

#include <algorithm>
#include <cstdint>
#include <sstream>
#include <vector>

namespace passes::output {
namespace {

std::ostream& write_node_label(std::ostream& output, Node node) {
    if (const auto* number = std::get_if<std::int64_t>(&node)) {
        return output << *number;
    }
    return output << (std::get<Boundary>(node) == Boundary::Start ? "Start" : "End");
}

}  // namespace

std::string to_dot(const Adjacency& adjacency, const std::string& graph_name) {
    std::vector<Node> nodes;
    nodes.reserve(adjacency.size());
    for (const auto& [node, outgoing] : adjacency) {
        nodes.push_back(node);
    }
    std::sort(nodes.begin(), nodes.end());

    std::ostringstream output;
    output << "digraph \"" << graph_name << "\" {\n";
    for (const Node node : nodes) {
        write_node_label(output << "  \"", node) << "\";\n";
    }
    for (const Node from : nodes) {
        auto outgoing = adjacency.at(from);
        std::sort(outgoing.begin(), outgoing.end());
        for (const Node to : outgoing) {
            write_node_label(output << "  \"", from) << "\" -> \"";
            write_node_label(output, to) << "\";\n";
        }
    }
    output << "}\n";
    return output.str();
}

std::string format_topological_order(const analysis::TopologicalOrder& order) {
    std::ostringstream output;
    output << "Topological order:";
    for (const Node node : order) {
        write_node_label(output << ' ', node);
    }
    output << '\n';
    return output.str();
}

}  // namespace passes::output
