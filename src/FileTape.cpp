#include "FileTape.h"

#include <stdexcept>
#include <fstream>

FileTape::FileTape(const std::string& path) : path_(path) {} 

int FileTape::read() {
    throw std::logic_error("Read");
}

void FileTape::write(int value) {
    (void)value;
    throw std::logic_error("Write");
}

void FileTape::move_right() {
    throw std::logic_error("Right");
}

void FileTape::move_left() {
    throw std::logic_error("Left");
}

void FileTape::rewind() {
    throw std::logic_error("Rewind");
}

bool FileTape::eof() const {
    throw std::logic_error("EOF");
}