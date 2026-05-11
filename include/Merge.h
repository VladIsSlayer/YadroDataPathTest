#pragma once

#include "FileTape.h"

#include <cstddef>
#include <cstdint>
#include <vector>

inline void seek_element(FileTape& tape, std::size_t index) {
    tape.rewind();
    for (std::size_t i = 0; i < index; ++i) {
        tape.move_right();
    }
}

inline void merge_runs(FileTape& left, std::size_t off_left, std::size_t len_left, FileTape& right,
                       std::size_t off_right, std::size_t len_right, FileTape& out,
                       std::size_t out_off) {
    seek_element(left, off_left);
    seek_element(right, off_right);
    seek_element(out, out_off);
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

inline void copy_run(FileTape& src, std::size_t src_off, std::size_t len, FileTape& dst,
                     std::size_t dst_off) {
    seek_element(src, src_off);
    seek_element(dst, dst_off);
    for (std::size_t i = 0; i < len; ++i) {
        dst.write(src.read());
        src.move_right();
        dst.move_right();
    }
}

inline void copy_tape_to_tape(FileTape& src, FileTape& dst, std::size_t count) {
    src.rewind();
    dst.rewind();
    for (std::size_t i = 0; i < count; ++i) {
        dst.write(src.read());
        src.move_right();
        dst.move_right();
    }
}

// Серии с чётными индексами подряд на tape_even, с нечётными — на tape_odd.
// Пары сливаются на out0/out1 по очереди; длины новых серий — в out_lens.
inline void merge_pass(FileTape& tape_even, FileTape& tape_odd, FileTape& out0, FileTape& out1,
                       const std::vector<std::size_t>& run_lens,
                       std::vector<std::size_t>& out_lens) {
    out_lens.clear();
    std::size_t end0 = 0;
    std::size_t end1 = 0;
    const std::size_t R = run_lens.size();
    const std::size_t pairs = R / 2;

    for (std::size_t p = 0; p < pairs; ++p) {
        const std::size_t lenL = run_lens[2 * p];
        const std::size_t lenR = run_lens[2 * p + 1];
        std::size_t offL = 0;
        for (std::size_t i = 0; i < p; ++i) {
            offL += run_lens[2 * i];
        }
        std::size_t offR = 0;
        for (std::size_t i = 0; i < p; ++i) {
            offR += run_lens[2 * i + 1];
        }
        if (p % 2 == 0) {
            merge_runs(tape_even, offL, lenL, tape_odd, offR, lenR, out0, end0);
            end0 += lenL + lenR;
        } else {
            merge_runs(tape_even, offL, lenL, tape_odd, offR, lenR, out1, end1);
            end1 += lenL + lenR;
        }
        out_lens.push_back(lenL + lenR);
    }

    if (R % 2 == 1) {
        const std::size_t last = R - 1;
        const std::size_t len = run_lens[last];
        if (last % 2 == 0) {
            std::size_t off = 0;
            for (std::size_t j = 0; j < last; j += 2) {
                off += run_lens[j];
            }
            copy_run(tape_even, off, len, out0, end0);
            end0 += len;
        } else {
            std::size_t off = 0;
            for (std::size_t j = 1; j < last; j += 2) {
                off += run_lens[j];
            }
            copy_run(tape_odd, off, len, out1, end1);
            end1 += len;
        }
        out_lens.push_back(len);
    }
}
