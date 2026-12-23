// SPDX-License-Identifier: MIT
#include "orbit128_cuda.cuh"
#include <cstdio>
#include <vector>

struct Statistics { double sum, sum_squares; std::uint64_t count; };

__global__ void calculate(orbit128::CudaView rng, Statistics* results,
    std::uint64_t numbers_per_stream, int* failed)
{
    const auto id = std::uint64_t(blockIdx.x) * blockDim.x + threadIdx.x;
    if (id >= rng.count) return;
    constexpr std::size_t batch_size = 256;
    double buffer[batch_size]; // Личный буфер нити GPU на batch_size чисел.
    Statistics stats{};
    while (stats.count < numbers_per_stream) {
        const auto remaining = numbers_per_stream - stats.count;
        const auto count = remaining < batch_size ? remaining : batch_size;
        // Заполняем буфер; состояние ID сохраняется в пуле.
        const auto status = orbit128::cuda_fill(rng, id, buffer, count);
        if (status != orbit128::Status::ok) {
            atomicCAS(failed, 0, static_cast<int>(status));
            return;
        }
        for (std::uint64_t i = 0; i < count; ++i) {
            stats.sum += buffer[i];
            stats.sum_squares += buffer[i] * buffer[i];
        }
        stats.count += count;
    }
    results[id] = stats;
}

int main()
{
    // 4000 состояний по 10 000 чисел: всего 40 млн.
    constexpr std::uint64_t stream_count = 4000;
    constexpr std::uint64_t numbers_per_stream = 10'000;
    constexpr std::uint64_t section_size = 1000;
    orbit128::CudaPool* pool = nullptr;
    Statistics* device_results = nullptr;
    int* device_failed = nullptr;
    std::vector<Statistics> results(stream_count);
    auto cleanup = [&] {
        cudaFree(device_failed);
        cudaFree(device_results);
        orbit128::cuda_destroy(pool);
    };
    auto check = [](cudaError_t error) {
        if (error == cudaSuccess) return true;
        std::fprintf(stderr, "%s\n", cudaGetErrorString(error));
        return false;
    };
    const auto status = orbit128::cuda_create_extending(&pool, stream_count, section_size);
    if (status != orbit128::Status::ok) {
        std::fprintf(stderr, "Orbit128 status=%u\n", static_cast<unsigned>(status));
        return 1;
    }
    if (!check(cudaMalloc(reinterpret_cast<void**>(&device_results), results.size() * sizeof(Statistics))) ||
        !check(cudaMalloc(reinterpret_cast<void**>(&device_failed), sizeof(int))) ||
        !check(cudaMemset(device_failed, 0, sizeof(int)))) {
        cleanup(); return 1;
    }
    const auto view = orbit128::cuda_view(pool);
    calculate<<<static_cast<unsigned>((stream_count + 255) / 256), 256>>>(
        view, device_results, numbers_per_stream, device_failed);
    if (!check(cudaGetLastError()) || !check(cudaDeviceSynchronize())) {
        cleanup(); return 1;
    }
    int failed = 0;
    if (!check(cudaMemcpy(&failed, device_failed, sizeof(int), cudaMemcpyDeviceToHost)) || failed ||
        !check(cudaMemcpy(results.data(), device_results, results.size() * sizeof(Statistics), cudaMemcpyDeviceToHost))) {
        cleanup(); return 1;
    }
    // Объединяем результаты GPU-задач.
    double sum = 0, sum_squares = 0;
    std::uint64_t count = 0;
    for (const auto& stats : results) {
        sum += stats.sum; sum_squares += stats.sum_squares; count += stats.count;
    }
    cleanup();
    if (count != stream_count * numbers_per_stream) return 1;
    const double mean = sum / static_cast<double>(count);
    const double variance = sum_squares / static_cast<double>(count) - mean * mean;
    std::printf("count=%llu mean=%.12f variance=%.12f\n",
        static_cast<unsigned long long>(count), mean, variance);
}
