#include "TapeSorter.h"
#include "FileTape.h"
#include "Sort.h"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <vector>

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
        std::ofstream out_tmp1("tmp/run_1.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp2("tmp/run_2.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp3("tmp/run_3.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp4("tmp/run_4.bin", std::ios::binary | std::ios::trunc);
        if (!out_init.is_open() || !out_tmp1.is_open() || !out_tmp2.is_open() || !out_tmp3.is_open() || !out_tmp4.is_open()) {
            throw std::runtime_error("Failed to open output or testing files: " + outputPath_ + " tmp/run_1.bin tmp/run_2.bin tmp/run_3.bin tmp/run_4.bin");
        }
        if (bytes > 0) {
            out_init.seekp(bytes - 1, std::ios::beg);
            out_tmp1.seekp(bytes - 1, std::ios::beg);
            out_tmp2.seekp(bytes - 1, std::ios::beg);
            out_tmp3.seekp(bytes - 1, std::ios::beg);
            out_tmp4.seekp(bytes - 1, std::ios::beg);
            char zero = 0;
            out_init.write(&zero, 1);
            out_tmp1.write(&zero, 1);
            out_tmp2.write(&zero, 1);
            out_tmp3.write(&zero, 1);
            out_tmp4.write(&zero, 1);
            if (!out_init) {
                throw std::runtime_error("Failed to resize output file: " + outputPath_);
            }
        }
    }

    FileTape inputTape(inputPath_);
    FileTape outputTape(outputPath_);

    FileTape tmp1("tmp/run_1.bin");
    FileTape tmp2("tmp/run_2.bin");
    FileTape tmp3("tmp/run_3.bin");
    FileTape tmp4("tmp/run_4.bin");
    
    /*
    std::int32_t value;
    while (!inputTape.eof()) {
        value = inputTape.read();
        outputTape.write(value);
        inputTape.move_right();
        outputTape.move_right();
    }
    std::cout << "End of input file" << std::endl;
    */

    std::size_t const size_block = maxMemory_ / sizeof(std::int32_t);
    while (!inputTape.eof()) {

        sort(inputTape, tmp1, size_block);
    }
}