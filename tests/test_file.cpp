// Юнит- и интеграционные тесты: лента (FileTape), лимит RAM/ini (TapeTiming), сквозная сортировка (TapeSorter).
#include <gtest/gtest.h>

#include <algorithm>
#include <cstdint>
#include <fstream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "FileTape.h"
#include "TapeSorter.h"
#include "TapeTiming.h"

namespace {

// Сброс глобальных задержек между тестами, чтобы не зависеть от порядка запуска.
void reset_delays() {
    tapeDelays() = TapeDelays{};
}

// Файл фиксированной длины (для выходной ленты перед сортировкой).
void resize_binary_file(const std::string& path, std::size_t bytes) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    ASSERT_TRUE(f.is_open());
    if (bytes > 0) {
        f.seekp(static_cast<std::streamoff>(bytes - 1));
        const char zero = 0;
        f.write(&zero, 1);
    }
}

// Бинарный вход из заданных int32.
void write_int32_file(const std::string& path, const std::vector<std::int32_t>& values) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    ASSERT_TRUE(f.is_open());
    for (const std::int32_t v : values) {
        f.write(reinterpret_cast<const char*>(&v), sizeof(v));
    }
}

// Воспроизводимый «случайный» вход (фиксированный seed).
void write_random_int32_file(const std::string& path, std::size_t count) {
    std::ofstream f(path, std::ios::binary | std::ios::trunc);
    ASSERT_TRUE(f.is_open());
    std::mt19937 gen(42);
    std::uniform_int_distribution<std::int32_t> dist(-1'000'000, 1'000'000);
    for (std::size_t i = 0; i < count; ++i) {
        const std::int32_t v = dist(gen);
        f.write(reinterpret_cast<const char*>(&v), sizeof(v));
    }
}

// Чтение бинарника целиком как вектор int32 (для проверки результата сортировки).
std::vector<std::int32_t> read_int32_file(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    std::vector<std::int32_t> out;
    if (!in) {
        return out;
    }
    in.seekg(0, std::ios::end);
    const auto bytes = in.tellg();
    if (bytes <= 0 || bytes % 4 != 0) {
        return out;
    }
    const std::size_t n = static_cast<std::size_t>(bytes) / sizeof(std::int32_t);
    in.seekg(0);
    out.resize(n);
    in.read(reinterpret_cast<char*>(out.data()), static_cast<std::streamsize>(bytes));
    return out;
}

// Выход — неубывающая перестановка входа (как в verify_sort).
bool is_sorted_permutation_of(const std::vector<std::int32_t>& input,
                              const std::vector<std::int32_t>& output) {
    if (input.size() != output.size()) {
        return false;
    }
    auto a = input;
    auto b = output;
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    return a == b && std::is_sorted(output.begin(), output.end());
}

// Сортировка без реальных пауз (быстрые интеграционные проверки).
void run_tape_sorter_zero_delays(const std::string& in_path, const std::string& out_path) {
    tapeDelays().read_ms = 0;
    tapeDelays().write_ms = 0;
    tapeDelays().move_right_ms = 0;
    tapeDelays().move_left_ms = 0;
    tapeDelays().rewind_base_ms = 0;
    tapeDelays().rewind_per_element_ms = 0;
    TapeSorter sorter(in_path, out_path);
    sorter.sort();
}

} // namespace

// --- TapeTiming ---

TEST(TapeTimingTest, LoadsIni) {
    reset_delays();
    const std::string path = "tmp/unit_test_tape_timing.ini";
    {
        std::ofstream out(path);
        ASSERT_TRUE(out.is_open());
        out << "# comment\n";
        out << "read_ms=7\n";
        out << "write_ms=3\n";
        out << "move_ms=11\n";
        out << "rewind_base_ms=2\n";
        out << "rewind_per_element_ms=5\n";
        out << "max_ram_bytes=1024\n";
        out << "ram_usage_fraction=0.5\n";
    }
    loadTapeDelaysFromFile(path);
    EXPECT_EQ(tapeDelays().read_ms, 7);
    EXPECT_EQ(tapeDelays().write_ms, 3);
    EXPECT_EQ(tapeDelays().move_right_ms, 11);
    EXPECT_EQ(tapeDelays().move_left_ms, 11);
    EXPECT_EQ(tapeDelays().rewind_base_ms, 2);
    EXPECT_EQ(tapeDelays().rewind_per_element_ms, 5);
    EXPECT_EQ(tapeDelays().max_ram_bytes, 1024u);
    EXPECT_DOUBLE_EQ(tapeDelays().ram_usage_fraction, 0.5);
    EXPECT_EQ(effective_sort_buffer_bytes(), 512u);
    EXPECT_EQ(sort_run_element_capacity(), 128u);
    reset_delays();
}

TEST(TapeTimingTest, MissingIniDoesNotChangeSettings) {
    reset_delays();
    tapeDelays().read_ms = 33;
    loadTapeDelaysFromFile("tmp/__no_such_config_file__.ini");
    EXPECT_EQ(tapeDelays().read_ms, 33);
    reset_delays();
}

TEST(TapeTimingTest, RamFractionClampedLow) {
    reset_delays();
    tapeDelays().max_ram_bytes = 1000;
    tapeDelays().ram_usage_fraction = 0.01;
    const std::size_t eff = effective_sort_buffer_bytes();
    EXPECT_EQ(eff, 50u);
    reset_delays();
}

// --- FileTape ---

TEST(FileTapeTest, ReadWriteRewindAndEof) {
    reset_delays();
    const std::string path = "tmp/unit_test_tape.bin";
    resize_binary_file(path, 4 * 3);

    FileTape tape(path);
    ASSERT_FALSE(tape.eof());
    tape.write(100);
    tape.move_right();
    tape.write(-50);
    tape.move_right();
    tape.write(42);
    tape.rewind();

    EXPECT_EQ(tape.read(), 100);
    tape.move_right();
    EXPECT_EQ(tape.read(), -50);
    tape.move_right();
    EXPECT_EQ(tape.read(), 42);
    tape.move_right();
    EXPECT_TRUE(tape.eof());
}

TEST(FileTapeTest, RejectsFileSizeNotMultipleOfInt32) {
    reset_delays();
    const std::string path = "tmp/unit_test_bad_size.bin";
    {
        std::ofstream f(path, std::ios::binary | std::ios::trunc);
        ASSERT_TRUE(f.is_open());
        const char buf[5] = {0, 0, 0, 0, 0};
        f.write(buf, 5);
    }
    EXPECT_THROW(FileTape tape(path), std::runtime_error);
}

TEST(FileTapeTest, ReadPastEndThrows) {
    reset_delays();
    const std::string path = "tmp/unit_test_one_cell.bin";
    resize_binary_file(path, 4);
    FileTape tape(path);
    tape.read();
    tape.move_right();
    ASSERT_TRUE(tape.eof());
    EXPECT_THROW(static_cast<void>(tape.read()), std::runtime_error);
}

// --- Memory budget ---

TEST(MemoryBudgetTest, BufferUsesOnlyFractionOfRamLimit) {
    reset_delays();
    tapeDelays().max_ram_bytes = 400;
    tapeDelays().ram_usage_fraction = 0.5;
    const std::size_t eff = effective_sort_buffer_bytes();
    const std::size_t cap = sort_run_element_capacity();
    EXPECT_EQ(eff, 200u);
    EXPECT_LE(cap * sizeof(std::int32_t), eff);
    EXPECT_LE(eff, tapeDelays().max_ram_bytes);
    reset_delays();
}

TEST(MemoryBudgetTest, SortBlockDoesNotExceedEffectiveBudget) {
    reset_delays();
    tapeDelays().max_ram_bytes = 10 * 1024;
    tapeDelays().ram_usage_fraction = 0.8;
    const std::size_t eff = effective_sort_buffer_bytes();
    const std::size_t block_elems = sort_run_element_capacity();
    EXPECT_LE(block_elems * sizeof(std::int32_t), eff);
    reset_delays();
}

// --- TapeSorter (интеграция) ---

TEST(TapeSorterTest, EmptyInputProducesEmptyOutput) {
    reset_delays();
    const std::string in_path = "tmp/test_empty_in.bin";
    const std::string out_path = "tmp/test_empty_out.bin";
    {
        std::ofstream f(in_path, std::ios::binary | std::ios::trunc);
        ASSERT_TRUE(f.is_open());
    }
    run_tape_sorter_zero_delays(in_path, out_path);
    const auto out = read_int32_file(out_path);
    EXPECT_TRUE(out.empty());
    reset_delays();
}

TEST(TapeSorterTest, SingleElementUnchangedOrder) {
    reset_delays();
    const std::string in_path = "tmp/test_one_in.bin";
    const std::string out_path = "tmp/test_one_out.bin";
    write_int32_file(in_path, {42});
    resize_binary_file(out_path, 4);
    run_tape_sorter_zero_delays(in_path, out_path);
    const auto out = read_int32_file(out_path);
    ASSERT_EQ(out.size(), 1u);
    EXPECT_EQ(out[0], 42);
    reset_delays();
}

TEST(TapeSorterTest, DeterministicSmallArray) {
    reset_delays();
    tapeDelays().max_ram_bytes = 64 * 1024;
    tapeDelays().ram_usage_fraction = 0.75;
    const std::string in_path = "tmp/test_det_in.bin";
    const std::string out_path = "tmp/test_det_out.bin";
    const std::vector<std::int32_t> data = {9, 1, 5, 3, 8, 2, 7, 4, 6};
    write_int32_file(in_path, data);
    resize_binary_file(out_path, data.size() * sizeof(std::int32_t));
    run_tape_sorter_zero_delays(in_path, out_path);
    EXPECT_TRUE(is_sorted_permutation_of(data, read_int32_file(out_path)));
    reset_delays();
}

TEST(TapeSorterTest, SmallRamForcesMultipleRunsAndMerge) {
    reset_delays();
    // effective ≈ 16 байт → 4 int32 в блоке; 11 элементов → три серии (в т.ч. нечётное R на первом merge).
    tapeDelays().max_ram_bytes = 32;
    tapeDelays().ram_usage_fraction = 0.5;
    const std::string in_path = "tmp/test_merge_in.bin";
    const std::string out_path = "tmp/test_merge_out.bin";
    const std::vector<std::int32_t> data = {12, 3, 7, 1, 9, 4, 2, 11, 5, 8, 6};
    write_int32_file(in_path, data);
    resize_binary_file(out_path, data.size() * sizeof(std::int32_t));
    run_tape_sorter_zero_delays(in_path, out_path);
    EXPECT_TRUE(is_sorted_permutation_of(data, read_int32_file(out_path)));
    reset_delays();
}

TEST(TapeSorterTest, RandomDataSeveralSizes) {
    reset_delays();
    tapeDelays().max_ram_bytes = 2048;
    tapeDelays().ram_usage_fraction = 0.75;
    const std::string in_path = "tmp/test_rand_in.bin";
    const std::string out_path = "tmp/test_rand_out.bin";
    for (const std::size_t n : {16u, 64u, 200u}) {
        write_random_int32_file(in_path, n);
        resize_binary_file(out_path, n * sizeof(std::int32_t));
        run_tape_sorter_zero_delays(in_path, out_path);
        const auto in_vec = read_int32_file(in_path);
        const auto out_vec = read_int32_file(out_path);
        EXPECT_TRUE(is_sorted_permutation_of(in_vec, out_vec)) << "n=" << n;
    }
    reset_delays();
}
