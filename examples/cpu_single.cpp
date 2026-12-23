// SPDX-License-Identifier: MIT
#include "orbit128_rng.hpp"
#include <cstdio>

int main() {
    try {
        // v4, один поток, участки по 1 млн чисел с автопродолжением.
        auto rng = orbit128::Rng::extending();
        for (int i = 0; i < 5; ++i) {
            const double x = rng(); // Следующее число.
            std::printf("%.17g\n", x);
        }
        // Состояние освобождается автоматически.
    } catch (const orbit128::RngError& error) {
        std::fprintf(stderr, "%s\n", error.what());
        return 1;
    }
}
