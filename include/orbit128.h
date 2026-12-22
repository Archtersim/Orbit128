// SPDX-License-Identifier: MIT
// Orbit128: генерация псевдослучайных чисел на CPU и GPU.
#ifndef ORBIT128_STATIC_H
#define ORBIT128_STATIC_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

// Коды завершения функций генерации.
enum orbit128_status {
    ORBIT128_OK = 0,
    ORBIT128_INVALID_ARGUMENT = 1,
    ORBIT128_OUT_OF_MEMORY = 2,
    ORBIT128_UNSUPPORTED_CPU = 3,
    ORBIT128_CUDA_ERROR = 4
};

// Массив output должен вмещать count элементов double.
// Каждый вызов начинает последовательность заново с начального состояния 1.
// При count == 0 можно передать output == NULL.

// v1: последовательная генерация.
int orbit128_generate_v1(double* output, uint64_t count);

// v2-v4: параллельная генерация; threads задаёт число потоков OpenMP (от 1).
int orbit128_generate_v2(double* output, uint64_t count, int threads);
int orbit128_generate_v3(double* output, uint64_t count, int threads);
int orbit128_generate_v4(double* output, uint64_t count, int threads);

// Возвращает 1, если CPU и операционная система поддерживают инструкции для v4.
int orbit128_v4_available(void);

// Возвращает текстовое описание кода завершения.
const char* orbit128_status_message(int status);

// v5: генерация на GPU с записью результата в массив output на CPU.
// block_size задаёт размер CUDA-блока: от 32 до 1024, кратный 32.
int orbit128_generate_v5(double* output, uint64_t count, int block_size);

#ifdef __cplusplus
}
#endif
#endif
