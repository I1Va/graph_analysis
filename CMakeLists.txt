cmake_minimum_required(VERSION 3.16)
project(GraphAnalysis LANGUAGES CXX)

add_executable(graph_analysis
    main.cpp
    Cli.cpp
    passes/ReadGraph.cpp
    passes/AddStartEnd.cpp
    passes/Acyclicity.cpp
    passes/TopologicalSort.cpp
    passes/Dominance.cpp
    passes/Render.cpp
)
target_include_directories(graph_analysis PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})
target_compile_features(graph_analysis PRIVATE cxx_std_17)
set_target_properties(graph_analysis PROPERTIES CXX_EXTENSIONS OFF)
