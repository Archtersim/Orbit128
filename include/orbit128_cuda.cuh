// SPDX-License-Identifier: MIT
#ifndef ORBIT128_BINARY_CUDA_CUH
#define ORBIT128_BINARY_CUDA_CUH
#include <cuda_runtime.h>
#include "orbit128_types.h"

namespace orbit128 {
struct CudaPool;
// Дескриптор пула для передачи в ядро по значению.
struct CudaView { void* states; std::uint64_t count; };

// Создают и инициализируют группу ID 0..stream_count-1 на текущем GPU.
Status cuda_create_fixed(CudaPool** result, std::uint64_t stream_count,
    std::uint64_t section_size = 1'000'000, std::uint64_t seed = 1) noexcept;
Status cuda_create_extending(CudaPool** result, std::uint64_t stream_count,
    std::uint64_t section_size = 1'000'000, std::uint64_t seed = 1) noexcept;
CudaView cuda_view(CudaPool* pool) noexcept;
// Освобождает пул после завершения использующих его ядер. nullptr допустим.
void cuda_destroy(CudaPool* pool) noexcept;

// Один ID использует одна нить за раз; разные ID могут работать параллельно.
// Выходные указатели должны быть доступны вызывающей нити GPU.
__device__ Status cuda_next_double(CudaView view, std::uint64_t id, double* value) noexcept;
__device__ Status cuda_fill(CudaView view, std::uint64_t id, double* buffer, std::uint64_t count) noexcept;
__device__ Status cuda_discard(CudaView view, std::uint64_t id, Offset128 count) noexcept;
__device__ Status cuda_remaining(CudaView view, std::uint64_t id, std::uint64_t* result) noexcept;
__device__ Status cuda_section_id(CudaView view, std::uint64_t id, Offset128* result) noexcept;
}
#endif
