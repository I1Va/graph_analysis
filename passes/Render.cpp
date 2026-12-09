#include "passes/Passes.h"

#include <cstdint>
#include <sstream>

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
    std::ostringstream output;
    output << "digraph \"" << graph_name << "\" {\n";
    for (const auto& [node, outgoing] : adjacency) {
        write_node_label(output << "  \"", node) << "\";\n";
    }
    for (const auto& [from, outgoing] : adjacency) {
        for (const Node to : outgoing) {
            write_node_label(output << "  \"", from) << "\" -> \"";
            write_node_label(output, to) << "\";\n";
        }
    }
    output << "}\n";
    return output.str();
}

}  // namespace passes::output
