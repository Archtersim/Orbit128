// SPDX-License-Identifier: MIT
#ifndef ORBIT128_BINARY_CPU_H
#define ORBIT128_BINARY_CPU_H
#include "orbit128_types.h"

namespace orbit128 {
struct CpuStream;

// При ошибке создания дескриптор сбрасывается в nullptr.
Status cpu_create_fixed(CpuStream** result, CpuVersion version,
    std::uint64_t id, std::uint64_t stream_count,
    std::uint64_t section_size = 1'000'000, std::uint64_t seed = 1) noexcept;
Status cpu_create_extending(CpuStream** result, CpuVersion version,
    std::uint64_t id, std::uint64_t stream_count,
    std::uint64_t section_size = 1'000'000, std::uint64_t seed = 1) noexcept;

// Один объект использует один поток за раз.
// Ошибка границ сохраняет состояние и выходные данные.
Status cpu_next_double(CpuStream* rng, double* value) noexcept;
Status cpu_fill(CpuStream* rng, double* buffer, std::uint64_t count) noexcept;
Status cpu_discard(CpuStream* rng, Offset128 count) noexcept;
Status cpu_remaining(const CpuStream* rng, std::uint64_t* result) noexcept;
Status cpu_section_id(const CpuStream* rng, Offset128* result) noexcept;
bool cpu_v4_available() noexcept;
void cpu_destroy(CpuStream* rng) noexcept;
}
#endif
