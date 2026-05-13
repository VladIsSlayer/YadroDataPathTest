// Загрузка задержек эмуляции ленты из INI и расчёт размера блока сортировки в RAM (лимит M).
#include "TapeTiming.h"

#include <algorithm>
#include <chrono>
#include <cctype>
#include <cmath>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>


// Вспомогательный разбор ini: trim, целые/дробные значения (только для этого .cpp).
namespace {

//Удаление пробелов из строки
std::string trim(std::string s) {
    const auto not_space = [](unsigned char c) { return !std::isspace(c); };
    s.erase(s.begin(), std::find_if(s.begin(), s.end(), not_space));
    s.erase(std::find_if(s.rbegin(), s.rend(), not_space).base(), s.end());
    return s;
}

bool parse_int(const std::string& s, int& out) {
    std::istringstream iss(s);
    iss >> out;
    return iss.eof() && !iss.fail();
}

bool parse_uint64(const std::string& s, std::size_t& out) {
    std::istringstream iss(s);
    unsigned long long v = 0;
    iss >> v;
    if (iss.fail() || !iss.eof()) {
        return false;
    }
    out = static_cast<std::size_t>(v);
    return true;
}

bool parse_double(const std::string& s, double& out) {
    std::istringstream iss(s);
    iss >> out;
    return iss.eof() && !iss.fail();
}

} // namespace

// Один объект настроек на процесс (читает FileTape и loadTapeDelaysFromFile).
TapeDelays& tapeDelays() {
    static TapeDelays d;
    return d;
}

// Пауза для эмуляции (вызывается из FileTape при операциях с лентой).
void sleep_ms(int ms) {
    if (ms > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(ms));
    }
}

// Байты под один буфер std::sort в фазе формирования серий: доля от max_ram_bytes с ограничениями.
std::size_t effective_sort_buffer_bytes() {

    const TapeDelays& d = tapeDelays();
    double frac = d.ram_usage_fraction;
    if (frac < 0.05) {
        frac = 0.05;
    }
    if (frac > 0.95) {
        frac = 0.95;
    }

    std::size_t maxb = d.max_ram_bytes;

    if (maxb == 0) {
        maxb = 5 * 1024;
    }

    const double usable = static_cast<double>(maxb) * frac;
    auto b = static_cast<std::size_t>(std::floor(usable));
    constexpr std::size_t min_b = sizeof(std::int32_t);

    if (b < min_b) {
        b = min_b;
    }

    return b;
}

// Сколько int32 помещается в буфер одной серии (для sort() по блокам).
std::size_t sort_run_element_capacity() {
    const std::size_t bytes = effective_sort_buffer_bytes();
    std::size_t n = bytes / sizeof(std::int32_t);
    return std::max<std::size_t>(1, n);
}

// key=value; при ошибке открытия файла настройки не меняются. В конце — полная замена глобального TapeDelays.
void loadTapeDelaysFromFile(const std::string& path) {
    std::ifstream in(path);
    if (!in) {
        return;
    }
    TapeDelays loaded;
    std::string line;
    while (std::getline(in, line)) {
        line = trim(line);
        if (line.empty() || line[0] == '#') {
            continue;
        }
        const auto eq = line.find('=');
        if (eq == std::string::npos) {
            continue;
        }
        const std::string key = trim(line.substr(0, eq));
        const std::string val = trim(line.substr(eq + 1));
        int n = 0;
        if (key == "max_ram_bytes") {
            std::size_t sz = 0;
            if (!parse_uint64(val, sz)) {
                std::cerr << "TapeTiming: skip invalid max_ram_bytes\n";
                continue;
            }
            loaded.max_ram_bytes = std::max<std::size_t>(sizeof(std::int32_t), sz);
            continue;
        }
        if (key == "ram_usage_fraction") {
            double x = 0;
            if (!parse_double(val, x) || x <= 0.0 || x > 1.0) {
                std::cerr << "TapeTiming: skip invalid ram_usage_fraction (use 0..1)\n";
                continue;
            }
            loaded.ram_usage_fraction = x;
            continue;
        }
        if (!parse_int(val, n) || n < 0) {
            std::cerr << "TapeTiming: skip invalid value for '" << key << "'\n";
            continue;
        }
        if (key == "read_ms") {
            loaded.read_ms = n;
        } else if (key == "write_ms") {
            loaded.write_ms = n;
        } else if (key == "move_right_ms") {
            loaded.move_right_ms = n;
        } else if (key == "move_left_ms") {
            loaded.move_left_ms = n;
        } else if (key == "rewind_base_ms") {
            loaded.rewind_base_ms = n;
        } else if (key == "rewind_per_element_ms") {
            loaded.rewind_per_element_ms = n;
        } else if (key == "move_ms") {
            loaded.move_right_ms = n;
            loaded.move_left_ms = n;
        }
    }
    tapeDelays() = loaded;
}
