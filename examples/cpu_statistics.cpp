// SPDX-License-Identifier: MIT
#include "orbit128_rng.hpp"
#include <array>
#include <cstdio>
#include <omp.h>

struct Statistics {
    std::uint64_t count = 0; // Количество чисел потока.
    double mean = 0;        // Оценка матожидания.
    double variance = 0;    // Оценка дисперсии.
};

int main() {
    constexpr int thread_count = 4; // Количество потоков OpenMP.
    constexpr std::uint64_t numbers_per_thread = 10'000'000;
    constexpr std::uint64_t section_size = 1'000'000;
    constexpr std::size_t batch_size = 1024;
    // По одной записи статистики на поток.
    std::array<Statistics, thread_count> statistics{};
    double total_sum = 0, total_sum_squares = 0; // Итоговые суммы.
    std::uint64_t total_count = 0;
    int errors = 0;
    omp_set_dynamic(0);

    // Создаём thread_count потоков; reduction объединит их результаты.
    #pragma omp parallel num_threads(thread_count) reduction(+:total_sum,total_sum_squares,total_count,errors)
    {
        const int id = omp_get_thread_num();
        if (omp_get_num_threads() != thread_count) {
            ++errors;
        } else try {
            // Личное состояние v4; ID совпадает с номером потока.
            auto rng = orbit128::Rng::extending(
                orbit128::CpuVersion::v4, id, thread_count, section_size);
            double buffer[batch_size]; // Личный буфер потока на batch_size чисел.
            double sum = 0, sum_squares = 0;
            std::uint64_t count = 0;
            while (count < numbers_per_thread) {
                const auto left = numbers_per_thread - count;
                const auto size = left < batch_size ? left : batch_size;
                // Генерируем следующую пачку в buffer.
                // После section_size чисел RNG продолжит на участке
                // id + thread_count, затем id + 2 * thread_count и далее.
                rng.fill(buffer, static_cast<std::size_t>(size));
                for (std::size_t i = 0; i < size; ++i) {
                    const double x = buffer[i]; // Здесь можно считать свою функцию от x.
                    sum += x;
                    sum_squares += x * x;
                }
                count += size;
            }
            const double mean = sum / static_cast<double>(count);
            statistics[id] = {count, mean, sum_squares / count - mean * mean};
            total_sum += sum;
            total_sum_squares += sum_squares;
            total_count += count;
        } catch (const orbit128::RngError& error) {
            // RNG сам продолжает участки. Здесь обрабатываем
            // конец диапазона позиций или ошибку API.
            std::fprintf(stderr, "%s\n", error.what());
            ++errors;
        } // Состояние освобождается автоматически.
    }
    if (errors || total_count != thread_count * numbers_per_thread) return 1;
    for (int id = 0; id < thread_count; ++id)
        std::printf("thread=%d mean=%.12f variance=%.12f\n", id,
            statistics[id].mean, statistics[id].variance);
    const double mean = total_sum / static_cast<double>(total_count);
    const double variance = total_sum_squares / total_count - mean * mean;
    std::printf("count=%llu mean=%.12f variance=%.12f\n",
        static_cast<unsigned long long>(total_count), mean, variance);
}
