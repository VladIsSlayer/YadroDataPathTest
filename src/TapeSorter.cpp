#include "TapeSorter.h"

#include <stdexcept>
#include <iostream>
#include <fstream>

TapeSorter::TapeSorter(std::string inputPath, std::string outputPath)
    : inputPath_(std::move(inputPath)), outputPath_(std::move(outputPath)) {}

void TapeSorter::sort() {
    std::ifstream input(inputPath_, std::ios::binary);
    std::ofstream output(outputPath_, std::ios::binary | std::ios::trunc);

    if (!input.is_open() || !output.is_open()) {
        std::cout << "Error opening input or output file" << std::endl;
        return;
    }
    char buf[65536];

    while (true) {
        input.read(buf, sizeof(buf));
        std::streamsize n = input.gcount();

        if (n > 0) {
            output.write(buf, n);
            if (!output) {
                std::cout << "Error writing to output file: " << outputPath_ << std::endl;
                return;
            }
        }
        if (n == 0) { 
            break;
        }
    }
    std::cout << "End of input file" << std::endl;
}