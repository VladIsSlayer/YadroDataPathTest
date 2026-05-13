#include "TapeSorter.h"
#include "TapeTiming.h"

#include <iostream>

int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 4) {
        std::cerr << "Usage: " << argv[0] << " <input_path> <output_path> [tape_config.ini]\n";
        return 1;
    }

    const char* config_path = (argc == 4) ? argv[3] : "tape_config.ini";
    loadTapeDelaysFromFile(config_path);

    TapeSorter sorter(argv[1], argv[2]);
    sorter.sort();
    return 0;
}
