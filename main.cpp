#include "Cli.h"
#include "passes/Passes.h"

#include <stdexcept>

int main(int argc, char* argv[]) {
    return run_cli(argc, argv, [](std::istream& input) {
        const auto graph = passes::modification::add_start_and_end(passes::input::read_graph(input));
        if (!passes::analysis::is_acyclic(graph)) {
            throw std::runtime_error("Graph contains a directed cycle");
        }
        const auto order = passes::analysis::topological_sort(graph);
        const auto dominators = passes::analysis::dominator_tree(graph, order);
        const auto postdominators = passes::analysis::postdominator_tree(graph, order);

        return Report{
            passes::output::format_topological_order(order),
            {
                {"graph.dot", passes::output::to_dot(graph.successors(), "Graph")},
                {"dominators.dot", passes::output::to_dot(dominators, "Dominators")},
                {"postdominators.dot", passes::output::to_dot(postdominators, "Postdominators")},
            },
        };
    });
}
