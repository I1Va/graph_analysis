#include "Cli.h"

#include <exception>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <stdexcept>

namespace fs = std::filesystem;

int run_cli(int argc, char* argv[], Report (*run_pipeline)(std::istream&)) {
    if (argc != 2 && argc != 3) {
        std::cerr << "Usage: graph_analysis <input file> [DOT output directory]\n";
        return 2;
    }

    try {
        const fs::path input_path = argv[1];
        const fs::path output_dir = argc == 3 ? argv[2] : ".";
        std::ifstream input(input_path);
        if (!input) {
            throw std::runtime_error("Failed to open input file " + input_path.string());
        }

        const Report report = run_pipeline(input);
        for (const auto& file : report.files) {
            const auto path = output_dir / file.filename;
            if (fs::exists(path) && fs::equivalent(input_path, path)) {
                throw std::runtime_error("Input file is the same as output file " +
                                         path.string());
            }
        }

        fs::create_directories(output_dir);
        for (const auto& file : report.files) {
            const auto path = output_dir / file.filename;
            std::ofstream output(path);
            if (!output) {
                throw std::runtime_error("Failed to open output file " + path.string());
            }
            output << file.contents;
            output.close();
            if (!output) {
                throw std::runtime_error("Failed to write output file " + path.string());
            }
        }

        std::cout << report.summary;
        return 0;
    } catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
