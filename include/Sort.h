#pragma once

#include "FileTape.h"

#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <vector>

// Читает с входной ленты до size_block элементов (или до конца), сортирует в RAM,
// записывает одну серию на outTape. Возвращает число записанных элементов.
std::size_t sort(FileTape& inputTape, FileTape& outTape, std::size_t size_block) {
    std::vector<std::int32_t> buffer;
    buffer.reserve(size_block);
    for (std::size_t i = 0; i < size_block; ++i) {
        if (inputTape.eof()) {
            break;
        }
        const std::int32_t value = inputTape.read();
        inputTape.move_right();
        buffer.push_back(value);
    }
    if (buffer.empty()) {
        return 0;
    }
    std::sort(buffer.begin(), buffer.end());
    for (const std::int32_t value : buffer) {
        outTape.write(value);
        outTape.move_right();
    }
    return buffer.size();
}
