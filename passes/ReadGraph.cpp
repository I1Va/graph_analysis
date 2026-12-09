#include "passes/Passes.h"

#include <charconv>
#include <cstdint>
#include <istream>
#include <sstream>
#include <stdexcept>
#include <system_error>

namespace passes::input {

Graph read_graph(std::istream& input) {
    Graph graph;
    std::size_t line_number = 0;

    const auto read_node = [&](const std::string& token) {
        std::int64_t number;
        const char* end = token.data() + token.size();
        const auto result = std::from_chars(token.data(), end, number);
        if (result.ec != std::errc{} || result.ptr != end) {
            throw std::runtime_error("line " + std::to_string(line_number) +
                                     ", incorrect node name \"" + token + "\"");
        }

        graph.add_node(number);
        return number;
    };

    for (std::string line; std::getline(input, line);) {
        ++line_number;
        std::istringstream row(line);
        std::string token;
        if (row >> token) {
            const Node from = read_node(token);
            while (row >> token) {
                graph.add_edge(from, read_node(token));
            }
        }
    }
    if (input.bad() || !input.eof()) {
        throw std::ios_base::failure("failed to read input");
    }

    return graph;
}

}  // namespace passes::input
