#pragma once

#include "FileTape.h"

#include <algorithm>
#include <vector>
#include <cstdint>
#include <string>


void sort(FileTape& inputTape, FileTape& tmp, std::size_t size_block) {
    std::int32_t value;
    
    std::vector<std::int32_t> buffer;
    for (std::size_t i = 0; i < size_block; ++i) {
        if (inputTape.eof()) {
            break;
        }
        value = inputTape.read();
        inputTape.move_right();
        buffer.push_back(value);
    }
    std::sort(buffer.begin(), buffer.end());
    for (const auto& value : buffer) {
        tmp.write(value);
        tmp.move_right();
    }

    inputTape.rewind();
    tmp.rewind();
    buffer.clear();
}