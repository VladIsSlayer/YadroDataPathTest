#include <algorithm>
#include <cstdint>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <vector>

namespace {
//Функция для чтения 32-битных чисел из файла
bool read_int32_file(const std::string& path, std::vector<std::int32_t>& out) {
    out.clear();

    std::ifstream in(path, std::ios::binary);
    if (!in) {
        std::cerr << "Failed to open: " << path << std::endl;
        return false;
    }
    in.seekg(0, std::ios::end);
    const std::streamoff bytes = in.tellg();
    if (bytes < 0) {
        std::cerr << "Failed to get size: " << path << std::endl;
        return false;
    } 
    if (bytes % static_cast<std::streamoff>(sizeof(std::int32_t)) != 0) {
        std::cerr << "File size is not a multiple of 4 bytes: " << path << std::endl;
        return false;
    } 

    
    const std::size_t n = static_cast<std::size_t>(bytes / sizeof(std::int32_t));
    in.seekg(0, std::ios::beg);
    out.resize(n);
    if (n > 0) {
        in.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(bytes));
        if (!in) {
            std::cerr << "Failed to read: " << path << std::endl;
            return false;
        }
    }
    return true;
}

} // namespace


int main(int argc, char* argv[]) {

    const std::string input_path = (argc >= 2) ? argv[1] : "tmp/input.bin";
    const std::string output_path = (argc >= 3) ? argv[2] : "tmp/output.bin";


    std::vector<std::int32_t> input;
    std::vector<std::int32_t> output;


    if (!read_int32_file(input_path, input)) {
        return 1;
    }

    if (!read_int32_file(output_path, output)) {
        return 1;
    }

    //Проверяем, что размеры входных и выходных лент совпадают
    if (input.size() != output.size()) {
        std::cerr << "FAIL: size mismatch input=" << input.size() << " output=" << output.size()
                  << std::endl;
        return 1;
    }

    //Проверяем, что выходные данные отсортированы
    if (!std::is_sorted(output.begin(), output.end())) {
        std::cerr << "FAIL: output is not sorted (non-decreasing)." << std::endl;
        return 1;
    }

    //Проверяем, что выходные данные являются перестановкой входных данных
    std::vector<std::int32_t> sorted_input = input;
    std::sort(sorted_input.begin(), sorted_input.end());
    if (sorted_input != output) {
        std::cerr << "FAIL: output is not the sorted permutation of input." << std::endl;
        return 1;
    }
    std::cout << "OK: output is sorted and matches sorted(input), " << output.size()
              << " int32 values." << std::endl;
    return 0;
}
