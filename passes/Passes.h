#pragma once

#include "Graph.hpp"

#include <iosfwd>
#include <string>
#include <vector>

namespace passes::input {

Graph read_graph(std::istream& input);

}  // namespace passes::input

namespace passes::modification {

Graph add_start_and_end(Graph graph);

}  // namespace passes::modification

namespace passes::analysis {

using TopologicalOrder = std::vector<Node>;

bool is_acyclic(const Graph& graph);

// Requires a directed acyclic graph.
TopologicalOrder topological_sort(const Graph& graph);

// Both analyses require the augmented DAG and its topological order from Start to End.
Adjacency dominator_tree(const Graph& graph, const TopologicalOrder& order);
Adjacency postdominator_tree(const Graph& graph, const TopologicalOrder& order);

}  // namespace passes::analysis

namespace passes::output {

std::string to_dot(const Adjacency& adjacency, const std::string& graph_name);
std::string format_topological_order(const analysis::TopologicalOrder& order);

}  // namespace passes::output
