// SPDX-License-Identifier: MIT
#ifndef ORBIT128_BINARY_TYPES_H
#define ORBIT128_BINARY_TYPES_H
#include <cstdint>

namespace orbit128 {
enum class Status : std::uint32_t {
    ok = 0,
    section_exhausted,
    range_exhausted,
    invalid_argument,
    out_of_memory,
    cuda_error,
    unsupported_cpu,
    internal_error
};
enum class CpuVersion : std::uint32_t { v1 = 1, v2 = 2, v3 = 3, v4 = 4 };

// 128-битное число: lo + hi * 2^64.
struct Offset128 { std::uint64_t lo, hi; };
}
#endif
