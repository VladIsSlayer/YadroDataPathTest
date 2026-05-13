#pragma once

#include <string>

//Класс для сортировки ленты
class TapeSorter {
    public:
        TapeSorter(std::string inputPath, std::string outputPath);
        void sort();

    private:
        std::string inputPath_;
        std::string outputPath_;
};