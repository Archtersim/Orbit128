# Orbit128

Готовые статические библиотеки генераторов с 128-битным состоянием:
CPU v1-v4 и CUDA v5. Интерфейс C++17.

Состояние сохраняется между вызовами; числа выдаются по одному или буферами.
Поддерживаются 128-битная адресация, фиксированные участки и автопродолжение.

## Выберите вариант

1. [Windows + GCC UCRT64: CPU v1-v4](#variant-1).
2. [Windows + MSVC: CPU v1-v4](#variant-2).
3. [Linux + GCC: CPU v1-v4](#variant-3).

[CUDA для Windows и Linux](#cuda) · [Описание API](API.md) · [Примеры](#examples) · [CMake](#cmake)

## Получить пакет

```text
git clone https://github.com/Archtersim/Orbit128.git
cd Orbit128
```

Все команды ниже выполняются из каталога пакета.

## Общие требования

- Windows x64 или Linux x86-64.
- Компилятор C++17 выбранного варианта.
- Для многопоточных CPU-примеров: OpenMP.
- Для v4: AVX2, BMI2 и FMA.
- Для CMake: CMake 3.20+ и Ninja.

<a id="variant-1"></a>

## 1. Windows: GCC UCRT64

Нужно установить: MSYS2 и GCC UCRT64. OpenMP поставляется вместе с GCC.

Откройте **MSYS2 UCRT64** через «Пуск» или из PowerShell:

```powershell
& "C:\msys64\ucrt64.exe"
```

В терминале UCRT64:

```bash
pacman -S --needed mingw-w64-ucrt-x86_64-gcc
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/cpu_statistics.cpp lib/gcc-ucrt64/liborbit128_cpu.a -o build/cpu-statistics.exe
./build/cpu-statistics.exe
```

Библиотека собрана GCC 16.1 UCRT64. Для запуска из PowerShell:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
.\build\cpu-statistics.exe
```

<a id="variant-2"></a>

## 2. Windows: MSVC

Нужно установить: Visual Studio Community или Build Tools, C++, MSVC x64/x86,
Windows SDK. Команды в **x64 Native Tools Command Prompt for VS**:

```bat
if not exist build mkdir build
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /openmp /Iinclude examples\cpu_statistics.cpp lib\msvc-x64\orbit128_cpu.lib /Fe:build\cpu-statistics.exe /Fo:build\cpu-statistics.obj
build\cpu-statistics.exe
```

Сборка: MSVC 19.50, x64, Release, `/MD`. Нужен совместимый toolset.

<a id="variant-3"></a>

## 3. Linux: GCC

Нужно установить: GCC/G++, OpenMP и средства сборки. Для Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/cpu_statistics.cpp lib/linux-x64/liborbit128_cpu.a -o build/cpu-statistics
./build/cpu-statistics
```

Сборка: Ubuntu 24.04, GCC 13.3, glibc 2.39. Нужны совместимые glibc,
libstdc++ и runtime OpenMP. Проверено в WSL2.

<a id="cuda"></a>

## Дополнительно: CUDA v5

Нужно установить: CUDA Toolkit 13.3, драйвер NVIDIA и совместимый компилятор CPU.
Библиотеки содержат `sm_86` и PTX `compute_86`; проверены на RTX 3090.

### Windows: CUDA + MSVC

В терминале разработчика Visual Studio с доступным `nvcc`:

```bat
if not exist build mkdir build
nvcc -O3 -std=c++17 -rdc=true --cudart shared -arch=sm_86 -Xcompiler=/MD,/utf-8 -Iinclude examples\cuda_statistics.cu lib\msvc-x64\orbit128_cuda.lib -o build\cuda-statistics.exe
build\cuda-statistics.exe
```

### Linux: CUDA + GCC

```bash
mkdir -p build
nvcc -O3 -std=c++17 -rdc=true --cudart shared -arch=sm_86 -Iinclude examples/cuda_statistics.cu lib/linux-x64/liborbit128_cuda.a -o build/cuda-statistics
./build/cuda-statistics
```

В WSL2 используется драйвер NVIDIA из Windows. Для CUDA-приложения нужны
`-rdc=true` и линковка через `nvcc`.

## Использование

```cpp
#include "orbit128_rng.hpp"

auto rng = orbit128::Rng::extending(); // v4, один ID, автопродолжение.
double x = rng();                     // Следующее число.
double buffer[1024];
rng.fill(buffer, 1024);               // Следующая пачка в буфер.
```

- `Rng::fixed()` - один участок, ошибка при выходе за его границу.
- `Rng::extending()` - автоматическое продолжение участками `id`, `id + n`, `id + 2*n`.
- Аргументы: версия, ID, общее число ID (`n`), размер участка, seed.
- По умолчанию: v4, ID 0, один ID, участок 1 млн, seed 1.
- Ошибки: `RngError`, код доступен через `error.status()`.
- Состояние освобождается автоматически; объект можно перемещать.

Закрепляйте ID за задачей. При фиксированных seed, размере участка и числе ID
последовательность каждого ID не зависит от расписания. Один объект использует
один поток за раз. [Базовый CPU API и CUDA API](API.md).

<a id="examples"></a>

## Примеры

- [Однопоточный пример](examples/cpu_single.cpp): пять вызовов `rng()`, без OpenMP.
- [CPU v4, буферами](examples/cpu_statistics.cpp): 4 потока по 10 млн чисел, статистика каждого потока и общий результат.
- [CPU v4, через rng()](examples/cpu_statistics_scalar.cpp): 4 потока по 10 млн одиночных вызовов, статистика каждого потока и общий результат.
- [CUDA v5](examples/cuda_statistics.cu): 4000 состояний по 10 тыс. чисел.

Примеры статистики CPU и CUDA используют автопродолжение и обрабатывают по 40 млн чисел:

```text
count=40000000 mean=0.500008199793 variance=0.083327845226
```

Для однопоточного примера замените `examples/cpu_statistics.cpp` на
`examples/cpu_single.cpp`; флаг OpenMP не требуется.

### Запуск примера с rng(): 4 потока

**Windows GCC, терминал MSYS2 UCRT64:**

```bash
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/cpu_statistics_scalar.cpp lib/gcc-ucrt64/liborbit128_cpu.a -o build/cpu-statistics-scalar.exe
./build/cpu-statistics-scalar.exe
```

**Windows MSVC, x64 Native Tools Command Prompt for VS:**

```bat
if not exist build mkdir build
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /openmp /Iinclude examples\cpu_statistics_scalar.cpp lib\msvc-x64\orbit128_cpu.lib /Fe:build\cpu-statistics-scalar.exe /Fo:build\cpu-statistics-scalar.obj
build\cpu-statistics-scalar.exe
```

**Linux GCC:**

```bash
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/cpu_statistics_scalar.cpp lib/linux-x64/liborbit128_cpu.a -o build/cpu-statistics-scalar
./build/cpu-statistics-scalar
```

Каждый поток вызывает `rng()` 10 млн раз с контролем участка и автопродолжением.
Оценки статистики совпадают с буферным примером с точностью вывода.

<a id="cmake"></a>

## Через CMake

Установите CMake и Ninja. Для Windows MSVC используйте терминал разработчика,
для Windows GCC - UCRT64. Команды `cmake` и `ninja` должны быть доступны
в `PATH` выбранного терминала.

```bash
cmake -S . -B build-cmake -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-cmake
```

Цели: `cpu_single`, `cpu_statistics`, `cpu_statistics_scalar`. Для CUDA добавьте
`-DORBIT128_LINK_CUDA=ON` к первой команде; появится `cuda_statistics`.

Запуск в Linux и UCRT64: `./build-cmake/cpu_statistics_scalar`.
В Windows cmd: `build-cmake\cpu_statistics_scalar.exe`.

Подключение в своём CMake-проекте:

```cmake
set(ORBIT128_BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)
add_subdirectory(path/to/Orbit128)
target_link_libraries(my_program PRIVATE Orbit128::CPU)
```

Если приложение использует OpenMP:

```cmake
find_package(OpenMP REQUIRED COMPONENTS CXX)
target_link_libraries(my_program PRIVATE OpenMP::OpenMP_CXX)
```

Для CUDA включите язык CUDA в `project(... LANGUAGES CXX CUDA)` и задайте
`ORBIT128_LINK_CUDA=ON` перед `add_subdirectory`. Для своей CUDA-цели:

```cmake
target_link_libraries(my_cuda_program PRIVATE Orbit128::CUDA)
set_target_properties(my_cuda_program PROPERTIES
    CUDA_STANDARD 17
    CUDA_ARCHITECTURES 86
    CUDA_SEPARABLE_COMPILATION ON
    CUDA_RUNTIME_LIBRARY Shared)
```

## Частые ошибки

- `cl`, `g++`, `nvcc` не найдены: проверьте установку и выбранный терминал.
- Не найдена DLL GCC: добавьте `C:\msys64\ucrt64\bin` в `PATH`.
- `unsupported_cpu`: для v4 нужны AVX2, BMI2 и FMA; проверка - `cpu_v4_available()`.
- Ошибка линковки CUDA: используйте `nvcc`, `-rdc=true` и CUDA-архив своей платформы.
- `section_exhausted`: запрос выходит за фиксированный участок; для автопродолжения выберите `extending`.
- `range_exhausted`: запрошенные позиции выходят за период последовательности.

## Состав

- `include/` - публичные объявления и C++-обёртка.
- `lib/gcc-ucrt64/`, `lib/msvc-x64/`, `lib/linux-x64/` - готовые статические библиотеки.
- `examples/` - примеры приложения с русскими комментариями.
- `BUILD-INFO.json`, `SHA256SUMS.txt` - параметры сборки и контрольные суммы.
- [MIT License](LICENSE), [CITATION.cff](CITATION.cff), [научный источник](NOTICE.md).
