#include "Cli.h"
#include "passes/Passes.h"

int main(int argc, char* argv[]) {
    return run_cli(argc, argv, [](std::istream& input) {
        const auto graph = passes::modification::add_start_and_end(passes::input::read_graph(input));

        return Report{
            {
                {"graph.dot", passes::output::to_dot(graph.successors(), "Graph")},
            },
        };
    });
}
