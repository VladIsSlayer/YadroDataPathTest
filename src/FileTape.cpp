#include "FileTape.h"
#include "TapeTiming.h"

#include <stdexcept>
#include <fstream>
#include <iostream>

//Конструктор класса FileTape (открывает файл и получает размер ленты)
FileTape::FileTape(const std::string& path) : path_(path) {
    std::ifstream tape(path_, std::ios::binary);
    if (!tape.is_open()) {
        throw std::runtime_error("Error opening file: " + path_);
    }
    tape.seekg(0, std::ios::end);
    const std::streamoff bytes = tape.tellg();
    if (bytes < 0) {
        throw std::runtime_error("Error getting file size: " + path_);
    }
    if (bytes % static_cast<std::streamoff>(sizeof(std::int32_t)) != 0) {
        throw std::runtime_error("Invalid tape file size (not multiple of int32): " + path_);
    }
    length_ = static_cast<std::size_t>(bytes / static_cast<std::streamoff>(sizeof(std::int32_t)));
    position_ = 0;
} 

//Чтение элемента с ленты

std::int32_t FileTape::read() {

    if (position_ >= length_) {
        throw std::runtime_error("Position is at the end of the tape");
    }

    std::ifstream tape(path_, std::ios::binary);

    if(!tape.is_open()) {
        throw std::runtime_error("Error opening file: " + path_);
    }
    
    std::int32_t value;
    tape.seekg(position_ * sizeof(std::int32_t));
    tape.read(reinterpret_cast<char*>(&value), sizeof(value));
    sleep_ms(tapeDelays().read_ms);
    return value;
}

//Запись элемента на ленту
void FileTape::write(std::int32_t value) {

    if (position_ >= length_) {
        throw std::runtime_error("Position is at the end of the tape");
    }

    std::fstream tape(path_, std::ios::in | std::ios::out | std::ios::binary);

    if(!tape.is_open()) {
        throw std::runtime_error("Error opening file: " + path_);
    }
    
    tape.seekp(position_ * sizeof(std::int32_t));
    tape.write(reinterpret_cast<char*>(&value), sizeof(value));
    sleep_ms(tapeDelays().write_ms);
}

//Перемещение на одну позицию вправо
void FileTape::move_right() {
    if (position_ >= length_) {
        std::cerr << "Error: position is at the end of the tape" << std::endl;
        return;
    }
    sleep_ms(tapeDelays().move_right_ms);
    ++position_;
}

//Перемещение на одну позицию влево
void FileTape::move_left() {
    if (position_ == 0) {
        std::cerr << "Error: position is 0" << std::endl;
        return;
    }
    sleep_ms(tapeDelays().move_left_ms);
    --position_;
}

//Перемещение на начало ленты
void FileTape::rewind() {
    const int rw = tapeDelays().rewind_base_ms
        + static_cast<int>(length_) * tapeDelays().rewind_per_element_ms;
    sleep_ms(rw);
    position_ = 0;
}

//Проверка, достигли конца ленты
bool FileTape::eof() const {
    return position_ >= length_;
}