# Directed Graph Analysis

Build with a C++17 compiler and CMake 3.16 or later. Use Graphviz to render DOT files.

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/graph_analysis example.txt result
```

The optional last argument sets the output directory. It defaults to the current directory. Rerunning the program overwrites the existing output files.

## Input format

Each nonblank line lists a node followed by zero or more successors, separated by whitespace. IDs are decimal `int64_t` values with an optional minus sign. Successor-only nodes are added automatically, and duplicate edges are ignored.

```text
3 5 7 2
5 9
7 9
```

## Output

The program adds an edge from `Start` to each node with no predecessors and an edge from each node with no successors to `End`. For an empty graph it adds `Start → End`. It writes the resulting graph to `graph.dot`, which you can render as a PNG with Graphviz.

The terminal shows a topological order, with every node appearing before its successors. If the graph contains a directed cycle, the program exits with code `1` before writing any output files.

`dominators.dot` contains the dominator tree rooted at `Start`. Each edge goes from an immediate dominator to the node it directly dominates.

`postdominators.dot` contains the postdominator tree rooted at `End`. Each edge goes from an immediate postdominator to its child in the tree.

```sh
dot -Tpng result/graph.dot -o result/graph.png
```

## Project structure

`main.cpp` declares the pipeline and output filenames. `Cli.cpp` parses arguments, opens the input, and writes the output.

`Graph.hpp` stores adjacency lists as vectors in hash maps keyed by node ID. The DOT renderer sorts node IDs for reproducible output.

1. `passes::input::read_graph` reads an input stream and returns a graph.
2. `passes::modification::add_start_and_end` takes the graph and returns it with the boundary nodes and edges.
3. `passes::analysis::is_acyclic` checks for directed cycles using iterative depth-first search.
4. `passes::analysis::topological_sort` takes an acyclic graph and returns the reverse finish order from iterative depth-first search.
5. `passes::analysis::dominator_tree` visits nodes in topological order and finds each immediate dominator as the nearest common ancestor of its predecessors in the tree.
6. `passes::analysis::postdominator_tree` uses the same algorithm with the edges and topological order reversed.
7. `passes::output` formats the graph and both trees as DOT and the topological order as text.
