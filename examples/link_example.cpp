// SPDX-License-Identifier: MIT
// Генерация чисел и расчёт оценок матожидания и дисперсии.
#include "orbit128.h"
#include <cstdio>
#include <cstdlib>
#include <exception>
#include <vector>

int main(int argc,char** argv) {
    // Параметры запуска: версия генератора, количество чисел и число потоков.
    // По умолчанию используем v4, 10 млн чисел и 4 потока OpenMP.
    const int version=argc>1?std::atoi(argv[1]):4;
    const uint64_t count=argc>2?std::strtoull(argv[2],nullptr,10):10'000'000;
    const int threads=argc>3?std::atoi(argv[3]):4;
    if(!count || count>SIZE_MAX/sizeof(double))return 1;
    try {
        // Выделяем массив для count чисел.
        std::vector<double> values(static_cast<size_t>(count));
        // Заполняем массив выбранной версией генератора.
        int status=ORBIT128_INVALID_ARGUMENT;
        switch(version) {
        case 1:status=orbit128_generate_v1(values.data(),count);break;
        case 2:status=orbit128_generate_v2(values.data(),count,threads);break;
        case 3:status=orbit128_generate_v3(values.data(),count,threads);break;
        case 4:status=orbit128_generate_v4(values.data(),count,threads);break;
#ifdef ORBIT128_WITH_CUDA
        case 5:status=orbit128_generate_v5(values.data(),count,256);break;
#endif
        }
        // При ошибке выводим её описание и завершаем программу.
        if(status!=ORBIT128_OK) {
            std::fprintf(stderr,"Orbit128: %s\n",orbit128_status_message(status));return 1;
        }
        // Накапливаем сумму чисел и сумму их квадратов.
        double sum=0,sum_sq=0;
        for(double x:values){sum+=x;sum_sq+=x*x;}
        // Вычисляем оценки матожидания и дисперсии.
        const double mean=sum/static_cast<double>(count);
        const double variance=sum_sq/static_cast<double>(count)-mean*mean;
        std::printf("v%d N=%llu mean=%.9f variance=%.9f\n",version,
                    static_cast<unsigned long long>(count),mean,variance);
    }catch(const std::exception& e){std::fprintf(stderr,"%s\n",e.what());return 1;}
}
