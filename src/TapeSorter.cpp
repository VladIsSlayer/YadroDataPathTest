#include "TapeSorter.h"
#include "FileTape.h"

#include <stdexcept>
#include <iostream>
#include <fstream>

TapeSorter::TapeSorter(std::string inputPath, std::string outputPath)
    : inputPath_(std::move(inputPath)), outputPath_(std::move(outputPath)) {}

void TapeSorter::sort() {


    std::ifstream in_size(inputPath_, std::ios::binary);
    if (!in_size.is_open()) {
        throw std::runtime_error("Failed to open input file: " + inputPath_);
    }
    in_size.seekg(0, std::ios::end);
    const std::streamoff bytes = in_size.tellg();
    if (bytes < 0) {
        throw std::runtime_error("Failed to get input file size: " + inputPath_);
    }


    {
        std::ofstream out_init(outputPath_, std::ios::binary | std::ios::trunc);
        if (!out_init.is_open()) {
            throw std::runtime_error("Failed to open output file: " + outputPath_);
        }
        if (bytes > 0) {
            out_init.seekp(bytes - 1, std::ios::beg);
            char zero = 0;
            out_init.write(&zero, 1);
            if (!out_init) {
                throw std::runtime_error("Failed to resize output file: " + outputPath_);
            }
        }
    }




    FileTape inputTape(inputPath_);
    FileTape outputTape(outputPath_);

    std::int32_t value;
    while (!inputTape.eof()) {
        value = inputTape.read();
        outputTape.write(value);
        inputTape.move_right();
        outputTape.move_right();
    }
    std::cout << "End of input file" << std::endl;
}