#pragma once

#include <cstddef>
#include <cstdint>
#include <map>
#include <set>
#include <variant>

enum class Boundary { Start, End };
using Node = std::variant<std::int64_t, Boundary>;
using Adjacency = std::map<Node, std::set<Node>>;

class Graph {
public:
    std::size_t size() const { return successors_.size(); }
    const Adjacency& successors() const { return successors_; }
    const Adjacency& predecessors() const { return predecessors_; }

    void add_node(Node node) {
        successors_.try_emplace(node);
        predecessors_.try_emplace(node);
    }

    void add_edge(Node from, Node to) {
        successors_.at(from).insert(to);
        predecessors_.at(to).insert(from);
    }

private:
    Adjacency successors_;
    Adjacency predecessors_;
};
