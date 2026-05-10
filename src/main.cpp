#include "TapeSorter.h"

#include <fstream>
#include <iostream>


int main(int argc, char* argv[]) {
    if (argc != 3) {
        std::cerr << "Usage: " << argv[0] << " <input_path> <output_path>" << std::endl;
        return 1;
    }

    TapeSorter sorter(argv[1], argv[2]);
    sorter.sort();
    return 0;
}