#pragma once

#include <string>

class TapeSorter {
    public:
        TapeSorter(std::string inputPath, std::string outputPath);
        void sort();

    private:
        std::string inputPath_;
        std::string outputPath_;
        std::size_t maxMemory_ = 5*8*1024; // 5 KB
};