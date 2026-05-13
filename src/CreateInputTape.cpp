#include <iostream>
#include <fstream>
#include <random>
#include <cstdint>

//Создание входной ленты (рандомные числа от -2'000'000'000 до 2'000'000'000)

int main() {

    std::ofstream out("tmp/input.bin", std::ios::binary | std::ios::trunc);

    if (!out.is_open()) {
        std::cerr << "Failed to open input.bin" << std::endl;
        return 1;
    }


    size_t size = 0;
    long long int size_test = 0;
    while (true) {
        std::cout << "Input size tape: ";
        std::cin >> size_test;
        if (size_test > 0) {
            size = size_test;
            break;
        }
        else {
            std::cerr << "Size must be greater than 0" << std::endl;
        }
    }


        
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<std::int32_t> dist(-2'000'000'000, 2'000'000'000);
    for (size_t i = 0; i < size; ++i) {
        std::int32_t value = dist(gen);
        out.write(reinterpret_cast<const char*>(&value), sizeof(value));
    }
    out.close();
    std::cout << "Input tape created" << std::endl;
    return 0;
}