#pragma once

#include "Graph.hpp"

#include <iosfwd>
#include <string>

namespace passes::input {

Graph read_graph(std::istream& input);

}  // namespace passes::input

namespace passes::modification {

Graph add_start_and_end(Graph graph);

}  // namespace passes::modification

namespace passes::output {

std::string to_dot(const Adjacency& adjacency, const std::string& graph_name);

}  // namespace passes::output
