#pragma once

#include <cstddef>
#include <string>

// Глобальные задержки эмуляции ленты (мс) и лимит RAM для фазы сортировки блоками в памяти.
struct TapeDelays {
    int read_ms = 0;
    int write_ms = 0;
    int move_right_ms = 0;
    int move_left_ms = 0;
    int rewind_base_ms = 0;
    int rewind_per_element_ms = 0;

    // Лимит памяти M по умолчанию 5 KiB.
    std::size_t max_ram_bytes = 5 * 1024;
    // Так как в алгоритме был взят вектор для размера отсортированных блоков + переменные, необходимо учитывать их размеры
    double ram_usage_fraction = 0.75;
};

//Ссылка на настройки задержек эмуляции ленты
TapeDelays& tapeDelays();

//Чтение задержек из файла
void loadTapeDelaysFromFile(const std::string& path);

//общая эмуляция задержки
void sleep_ms(int ms);

//Байты, доступные под один буфер сортировки блока
std::size_t effective_sort_buffer_bytes();

//Число int32 в одном блоке сортировки
std::size_t sort_run_element_capacity();
