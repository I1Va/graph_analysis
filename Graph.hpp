#pragma once

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <unordered_map>
#include <variant>
#include <vector>

enum class Boundary { Start, End };
using Node = std::variant<std::int64_t, Boundary>;
using Adjacency = std::unordered_map<Node, std::vector<Node>>;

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
        auto& outgoing = successors_.at(from);
        auto& incoming = predecessors_.at(to);
        const bool scan_outgoing = outgoing.size() <= incoming.size();
        const auto& neighbors = scan_outgoing ? outgoing : incoming;
        const Node neighbor = scan_outgoing ? to : from;
        if (std::find(neighbors.begin(), neighbors.end(), neighbor) != neighbors.end()) {
            return;
        }

        outgoing.push_back(to);
        incoming.push_back(from);
    }

private:
    Adjacency successors_;
    Adjacency predecessors_;
};
