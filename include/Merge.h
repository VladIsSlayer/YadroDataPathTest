#pragma once

#include "FileTape.h"

#include <cstddef>
#include <cstdint>
#include <vector>

// Слияние двух серий: головки left, right, out уже на первых элементах соответствующих серий.
inline void merge_runs(FileTape& left, std::size_t len_left, FileTape& right, std::size_t len_right,
                       FileTape& out) {

    std::size_t nL = len_left;
    std::size_t nR = len_right;

    while (nL > 0 && nR > 0) {
        const std::int32_t vl = left.read();
        const std::int32_t vr = right.read();
        if (vl <= vr) {
            out.write(vl);
            left.move_right();
            out.move_right();
            --nL;
        } else {
            out.write(vr);
            right.move_right();
            out.move_right();
            --nR;
        }
    }

    while (nL > 0) {
        out.write(left.read());
        left.move_right();
        out.move_right();
        --nL;
    }

    while (nR > 0) {
        out.write(right.read());
        right.move_right();
        out.move_right();
        --nR;
    }
}

// Копирование len элементов: головка src на первом элементе серии, dst — куда дописывать.
inline void copy_run(FileTape& src, std::size_t len, FileTape& dst) {
    for (std::size_t i = 0; i < len; ++i) {
        dst.write(src.read());
        src.move_right();
        dst.move_right();
    }
}

// Копирование всей ленты на другую
inline void copy_tape_to_tape(FileTape& src, FileTape& dst, std::size_t count) {
    src.rewind();
    dst.rewind();
    for (std::size_t i = 0; i < count; ++i) {
        dst.write(src.read());
        src.move_right();
        dst.move_right();
    }
}

// Вызов и подготовка к слиянию серий
inline void merge_pass(FileTape& tape_even, FileTape& tape_odd, FileTape& out0, FileTape& out1,
                       const std::vector<std::size_t>& run_lens,
                       std::vector<std::size_t>& out_lens) {
    out_lens.clear();

    tape_even.rewind();
    tape_odd.rewind();
    out0.rewind();
    out1.rewind();

    const std::size_t R = run_lens.size();
    const std::size_t pairs = R / 2;

    for (std::size_t p = 0; p < pairs; ++p) {
        const std::size_t lenL = run_lens[2 * p];
        const std::size_t lenR = run_lens[2 * p + 1];

        if (p % 2 == 0) {
            merge_runs(tape_even, lenL, tape_odd, lenR, out0);
        } else {
            merge_runs(tape_even, lenL, tape_odd, lenR, out1);
        }

        out_lens.push_back(lenL + lenR);
    }

    if (R % 2 == 1) {
        const std::size_t last = R - 1;
        const std::size_t len = run_lens[last];
        const bool tail_to_out1 = (pairs % 2 == 1);
        if (last % 2 == 0) {
            if (tail_to_out1) {
                copy_run(tape_even, len, out1);
            } else {
                copy_run(tape_even, len, out0);
            }
        } else {
            if (tail_to_out1) {
                copy_run(tape_odd, len, out1);
            } else {
                copy_run(tape_odd, len, out0);
            }
        }
        out_lens.push_back(len);
    }
}
