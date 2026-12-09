# Directed Graph Analysis

Build with a C++17 compiler and CMake 3.16 or later. Use Graphviz to render DOT files.

## Build and run

```sh
cmake -S . -B build
cmake --build build
./build/graph_analysis example.txt result
```

The optional last argument sets the output directory. It defaults to the current directory. Rerunning the program overwrites the existing output file.

## Input format

Each nonblank line lists a node followed by zero or more successors, separated by whitespace. IDs are decimal `int64_t` values with an optional minus sign. Successor-only nodes are added automatically, and duplicate edges are ignored.

```text
3 5 7 2
5 9
7 9
```

## Output

The program writes the input graph to `graph.dot`. Render it as a PNG with Graphviz.

```sh
dot -Tpng result/graph.dot -o result/graph.png
```

## Project structure

`main.cpp` declares the pipeline and output filename. `Cli.cpp` parses arguments, opens the input, and writes the output.

`Graph.hpp` stores adjacency lists keyed by the original `int64_t` IDs. Iteration visits numeric IDs in ascending order.

1. `passes::input::read_graph` reads an input stream and returns a graph.
2. `passes::output::to_dot` turns the successor lists into a DOT string.
