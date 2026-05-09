#include "TapeSorter.h"

#include <stdexcept>

TapeSorter::TapeSorter(std::string inputPath, std::string outputPath)
    : inputPath_(std::move(inputPath)), outputPath_(std::move(outputPath)) {}

void TapeSorter::sort() {
    throw std::logic_error("Sort");
}