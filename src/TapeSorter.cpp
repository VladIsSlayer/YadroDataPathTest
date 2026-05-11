#include "TapeSorter.h"
#include "FileTape.h"
#include "Merge.h"
#include "Sort.h"

#include <cstdint>
#include <fstream>
#include <stdexcept>
#include <utility>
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
    if (bytes == 0) {
        std::ofstream out_empty(outputPath_, std::ios::binary | std::ios::trunc);
        return;
    }

    {
        std::ofstream out_init(outputPath_, std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp1("tmp/run_1.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp2("tmp/run_2.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp3("tmp/run_3.bin", std::ios::binary | std::ios::trunc);
        std::ofstream out_tmp4("tmp/run_4.bin", std::ios::binary | std::ios::trunc);
        if (!out_init.is_open() || !out_tmp1.is_open() || !out_tmp2.is_open() || !out_tmp3.is_open()
            || !out_tmp4.is_open()) {
            throw std::runtime_error("Failed to open output or testing files: " + outputPath_
                                     + " tmp/run_1.bin tmp/run_2.bin tmp/run_3.bin tmp/run_4.bin");
        }
        out_init.seekp(bytes - 1, std::ios::beg);
        out_tmp1.seekp(bytes - 1, std::ios::beg);
        out_tmp2.seekp(bytes - 1, std::ios::beg);
        out_tmp3.seekp(bytes - 1, std::ios::beg);
        out_tmp4.seekp(bytes - 1, std::ios::beg);
        const char zero = 0;
        out_init.write(&zero, 1);
        out_tmp1.write(&zero, 1);
        out_tmp2.write(&zero, 1);
        out_tmp3.write(&zero, 1);
        out_tmp4.write(&zero, 1);
        if (!out_init) {
            throw std::runtime_error("Failed to resize output file: " + outputPath_);
        }
    }

    FileTape inputTape(inputPath_);
    FileTape outputTape(outputPath_);
    FileTape tmp1("tmp/run_1.bin");
    FileTape tmp2("tmp/run_2.bin");
    FileTape tmp3("tmp/run_3.bin");
    FileTape tmp4("tmp/run_4.bin");

    const std::size_t size_block =
        (maxMemory_ >= sizeof(std::int32_t)) ? (maxMemory_ / sizeof(std::int32_t)) : 1;

    std::vector<std::size_t> run_lengths;
    bool use_second_tmp = false;
    while (!inputTape.eof()) {
        const std::size_t n = ::sort(inputTape, use_second_tmp ? tmp2 : tmp1, size_block);
        if (n == 0) {
            break;
        }
        run_lengths.push_back(n);
        use_second_tmp = !use_second_tmp;
    }

    if (run_lengths.empty()) {
        return;
    }

    FileTape* src_even = &tmp1;
    FileTape* src_odd = &tmp2;
    FileTape* dst0 = &tmp3;
    FileTape* dst1 = &tmp4;

    while (run_lengths.size() > 1) {
        std::vector<std::size_t> next_lengths;
        merge_pass(*src_even, *src_odd, *dst0, *dst1, run_lengths, next_lengths);
        run_lengths.swap(next_lengths);
        std::swap(src_even, dst0);
        std::swap(src_odd, dst1);
    }

    copy_tape_to_tape(*src_even, outputTape, run_lengths[0]);
}
