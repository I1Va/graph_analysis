#pragma once

#include <iosfwd>
#include <string>
#include <vector>

struct OutputFile {
    std::string filename;
    std::string contents;
};

struct Report {
    std::string summary;
    std::vector<OutputFile> files;
};

int run_cli(int argc, char* argv[], Report (*run_pipeline)(std::istream&));
