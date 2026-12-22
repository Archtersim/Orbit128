# Orbit128

Генераторы псевдослучайных чисел с 128-битным состоянием: последовательная версия, OpenMP и CUDA.
Готовые статические библиотеки для Windows и Linux x86-64 с интерфейсом C и C++.

## Общие требования

- Windows x64 или Linux x86-64.
- Для CPU-версии v4: AVX2, BMI2 и FMA.
- Для подключения через CMake: CMake 3.20+.

## Выберите один из трёх вариантов

1. [Windows + GCC: CPU v1-v4](#variant-1).
2. [Windows + MSVC: CPU v1-v4](#variant-2).
3. [Linux + GCC: CPU v1-v4](#variant-3).

В каждом разделе указаны библиотеки, требования и команды линковки.

[Дополнительно: CUDA для Windows и Linux](#cuda) · [Использование](#usage) · [CMake](#cmake) · [Частые ошибки](#troubleshooting) · [Версии генератора](#versions)

### Получить библиотеку

```text
git clone https://github.com/Archtersim/Orbit128.git
cd Orbit128
```

Все команды ниже выполняются из папки с `CMakeLists.txt`.

---

<a id="variant-1"></a>
## Вариант 1. Windows + GCC (CPU)

Версии генератора: **v1-v4**. Библиотека: [`lib/gcc-ucrt64/liborbit128.a`](lib/gcc-ucrt64/liborbit128.a).

### Что установить

- MSYS2.
- GCC UCRT64 и OpenMP `libgomp`.

### Подготовить GCC

Откройте **MSYS2 UCRT64** через «Пуск» или из PowerShell:

```powershell
& "C:\msys64\ucrt64.exe"
```

**Далее в терминале MSYS2 UCRT64:**

```bash
pacman -Syu
pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-libgomp
```

### Сборка и запуск примера

Из папки проекта в **MSYS2 UCRT64**:

```bash
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/link_example.cpp lib/gcc-ucrt64/liborbit128.a -o build/example-gcc.exe
./build/example-gcc.exe 4 10000000 4
```

Библиотека собрана GCC 16.1 UCRT64 для Windows x64.
При запуске из PowerShell добавьте библиотеки GCC в `PATH`:

```powershell
$env:PATH = "C:\msys64\ucrt64\bin;" + $env:PATH
.\build\example-gcc.exe 4 10000000 4
```

---

<a id="variant-2"></a>
## Вариант 2. Windows + MSVC (CPU)

Версии генератора: **v1-v4**. Библиотека: [`lib/msvc-x64/orbit128.lib`](lib/msvc-x64/orbit128.lib).

### Что установить

- Visual Studio Community или Build Tools: C++, MSVC x64/x86, Windows SDK и OpenMP.
- Для CMake: компонент «Средства CMake C++ для Windows».

### Сборка и запуск примера

**Терминал: x64 Native Tools Command Prompt for VS.**

```cmd
if not exist build mkdir build
cl /nologo /O2 /MD /EHsc /std:c++17 /utf-8 /openmp /Iinclude examples\link_example.cpp lib\msvc-x64\orbit128.lib /Fe:build\example-msvc.exe
build\example-msvc.exe 4 10000000 4
```

Библиотека собрана MSVC 19.50 для x64, Release, `/MD`. Используйте совместимый toolset и `/MD`.

---

<a id="variant-3"></a>
## Вариант 3. Linux + GCC (CPU)

Версии генератора: **v1-v4**. Библиотека: [`lib/linux-x64/liborbit128.a`](lib/linux-x64/liborbit128.a).

### Что установить

- GCC/G++, OpenMP и средства сборки.
- Для CMake: CMake 3.20+ и Ninja.

**Ubuntu, терминал Linux:**

```bash
sudo apt update
sudo apt install build-essential cmake ninja-build
```

### Сборка и запуск примера

```bash
mkdir -p build
g++ -O3 -std=c++17 -fopenmp -Iinclude examples/link_example.cpp lib/linux-x64/liborbit128.a -o build/example-linux
./build/example-linux 4 10000000 4
```

Библиотека собрана GCC 13.3.0 на Ubuntu 24.04, glibc 2.39. Для запуска нужны
совместимые `libstdc++`, `libgomp` и glibc. Архивы Linux имеют формат ELF64.

---

<a id="cuda"></a>
## Дополнительно: CUDA v5

### Windows: CUDA + MSVC

Версия генератора: **v5**. Подключаются две библиотеки:

- [`lib/msvc-x64/orbit128.lib`](lib/msvc-x64/orbit128.lib).
- [`lib/msvc-x64/orbit128_cuda.lib`](lib/msvc-x64/orbit128_cuda.lib).

#### Что установить

- Visual Studio Community или Build Tools: C++, MSVC x64/x86, Windows SDK и OpenMP.
- CUDA Toolkit 13.3.
- GPU NVIDIA с compute capability 8.6+ и совместимый драйвер.

#### Сборка и запуск примера

**Терминал: x64 Native Tools Command Prompt for VS с доступным `nvcc`.**

```cmd
if not exist build mkdir build
nvcc -O3 -std=c++17 -DORBIT128_WITH_CUDA -Iinclude -Xcompiler=/MD,/openmp,/utf-8 examples\link_example.cpp lib\msvc-x64\orbit128.lib lib\msvc-x64\orbit128_cuda.lib -o build\example-cuda.exe
build\example-cuda.exe 5 10000000
```

Host-код библиотеки собран MSVC 19.50 с `/MD`, CUDA-код - NVCC 13.3.33.
В библиотеке находятся `sm_86` и PTX `compute_86`; проверена RTX 3090.
Пример использует CUDA-блок из 256 потоков.

### Linux: CUDA + GCC

Версия генератора: **v5**. Подключаются две библиотеки:

- [`lib/linux-x64/liborbit128.a`](lib/linux-x64/liborbit128.a).
- [`lib/linux-x64/liborbit128_cuda.a`](lib/linux-x64/liborbit128_cuda.a).

#### Что установить

- GCC/G++, OpenMP и средства сборки.
- CUDA Toolkit 13.3.
- GPU NVIDIA с compute capability 8.6+ и совместимый драйвер.

Для Ubuntu:

```bash
sudo apt update
sudo apt install build-essential
```

CUDA Toolkit устанавливается по [инструкции NVIDIA](https://docs.nvidia.com/cuda/archive/13.3.0/cuda-installation-guide-linux/index.html).
В WSL2 используется драйвер NVIDIA из Windows.

#### Сборка и запуск примера

В терминале Linux с доступным `nvcc`:

```bash
mkdir -p build
nvcc -O3 -std=c++17 -DORBIT128_WITH_CUDA -Iinclude -Xcompiler=-fopenmp examples/link_example.cpp lib/linux-x64/liborbit128.a lib/linux-x64/liborbit128_cuda.a -o build/example-cuda
./build/example-cuda 5 10000000
```

Библиотека собрана NVCC 13.3.73 с GCC 13.3.0 на Ubuntu 24.04, glibc 2.39.
Содержит `sm_86` и PTX `compute_86`; проверена на RTX 3090 в WSL2.
Пример использует CUDA-блок из 256 потоков.

---

<a id="usage"></a>
## Использование

Подключите `include/orbit128.h` и библиотеки выбранного варианта.

```cpp
#include "orbit128.h"

int main() {
    double values[1024];
    int status = orbit128_generate_v4(values, 1024, 4);
    return status == ORBIT128_OK ? 0 : 1;
}
```

Память под `count` элементов `double` выделяет приложение. Функция заполняет массив
числами на `[0, 1)`. Все версии выдают одну последовательность; каждый вызов начинает
её заново с начального состояния `1`.

```text
orbit128_generate_v1(output, count)
orbit128_generate_v2(output, count, threads)
orbit128_generate_v3(output, count, threads)
orbit128_generate_v4(output, count, threads)
orbit128_generate_v5(output, count, block_size)
```

- `output` - массив результатов.
- `count` - количество чисел.
- `threads` - число потоков OpenMP, не меньше 1.
- `block_size` - размер CUDA-блока: от 32 до 1024, кратный 32.

Успех - `ORBIT128_OK`. Описание ошибки возвращает `orbit128_status_message(status)`.
При `count == 0` допускается `output == NULL`.

[Полный пример](examples/link_example.cpp) считает оценки матожидания и дисперсии.
Параметры запуска: `версия количество_чисел потоки`. По умолчанию - v4, 10 млн чисел
и 4 потока. Для v5 запуск: `example 5 количество_чисел`; CUDA-блок содержит 256 потоков.

<a id="cmake"></a>
## Подключение через CMake

### Windows: MSVC (вариант 2)

```cmd
cmake -S . -B build-msvc -A x64
cmake --build build-msvc --config Release
build-msvc\Release\link_example.exe 4 10000000 4
```

Для Windows/CUDA добавьте `-DORBIT128_LINK_CUDA=ON` при настройке и запускайте версию `5`.

### Linux: GCC (вариант 3)

```bash
cmake -S . -B build-linux -G Ninja -DCMAKE_BUILD_TYPE=Release
cmake --build build-linux --parallel
./build-linux/link_example 4 10000000 4
```

Для Linux/CUDA добавьте `-DORBIT128_LINK_CUDA=ON` и запускайте версию `5`.

### Подключение к своему проекту

```cmake
add_subdirectory(path/to/Orbit128)
target_link_libraries(my_program PRIVATE Orbit128::Orbit128)
```

CMake выбирает библиотеку для операционной системы и компилятора, подключает OpenMP
и, при включении CUDA, её runtime.

---

<a id="troubleshooting"></a>
## Частые ошибки

<details>
<summary><strong>cl, g++ или nvcc не найден</strong></summary>

Для MSVC используйте терминал разработчика Visual Studio, для GCC - MSYS2 UCRT64.
Под Linux установите `build-essential`. Для `nvcc` установите CUDA Toolkit и проверьте `PATH`.

</details>

<details>
<summary><strong>Не найдены DLL GCC или libgomp.so</strong></summary>

В Windows добавьте `C:\msys64\ucrt64\bin` в `PATH` и откройте новый терминал.
В Ubuntu установите runtime OpenMP: `sudo apt install libgomp1`.

</details>

<details>
<summary><strong>Ошибка линковки или несовместимый runtime</strong></summary>

Для MSVC подключайте `lib/msvc-x64/orbit128.lib` и используйте `/MD`.
Для GCC UCRT64 подключайте `lib/gcc-ucrt64/liborbit128.a` и флаг `-fopenmp`.
Для GCC под Linux подключайте `lib/linux-x64/liborbit128.a` и флаг `-fopenmp`.
Собирайте приложение для x64.

</details>

<details>
<summary><strong>v4 возвращает ORBIT128_UNSUPPORTED_CPU</strong></summary>

Процессору и операционной системе нужна поддержка AVX2, BMI2 и FMA.
Проверка доступна через `orbit128_v4_available()`. На других CPU используйте v1–v3.

</details>

<details>
<summary><strong>v5 возвращает ORBIT128_CUDA_ERROR</strong></summary>

Проверьте драйвер NVIDIA, доступность GPU с compute capability 8.6+ и CUDA Toolkit 13.3.

</details>

---

<a id="versions"></a>
## Версии генератора

- **v1:** последовательная базовая версия с упакованным состоянием.
- **v2:** OpenMP и ручное умножение через 32-битные части.
- **v3:** OpenMP, `_umul128` в MSVC или `unsigned __int128` в GCC.
- **v4:** OpenMP, четыре цепочки с шагом `A^4` и AVX2.
- **v5:** CUDA и шаг `A^32` внутри warp.

Для v4 нужны AVX2, BMI2 и FMA. Дополнительные ISA-флаги при компиляции приложения
не требуются: машинный код генератора находится в библиотеке.

## Структура и лицензия

- `include/orbit128.h` - интерфейс C и C++.
- `lib/msvc-x64/` - библиотеки CPU и CUDA для MSVC.
- `lib/gcc-ucrt64/` - CPU-библиотека для GCC UCRT64.
- `lib/linux-x64/` - CPU- и CUDA-библиотеки для GCC под Linux.
- `examples/link_example.cpp` - пример линковки и расчёта статистики.
- `CMakeLists.txt` - подключение библиотек через CMake.
- `BUILD-INFO.json`, `SHA256SUMS.txt` - параметры сборки и контрольные суммы.
- [MIT License](LICENSE), [CITATION.cff](CITATION.cff), [научный источник](NOTICE.md).
