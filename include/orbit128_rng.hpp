// SPDX-License-Identifier: MIT
#ifndef ORBIT128_BINARY_RNG_HPP
#define ORBIT128_BINARY_RNG_HPP
#include "orbit128_cpu.h"
#include <memory>
#include <stdexcept>

namespace orbit128 {
// Исключение C++-обёртки; status() возвращает код ошибки API.
class RngError : public std::runtime_error {
public:
    explicit RngError(Status status) : std::runtime_error(message(status)), status_(status) {}
    Status status() const noexcept { return status_; }
private:
    Status status_;
    static const char* message(Status status) noexcept {
        switch (status) {
        case Status::section_exhausted: return "Orbit128: section exhausted";
        case Status::range_exhausted: return "Orbit128: position range exhausted";
        case Status::invalid_argument: return "Orbit128: invalid argument";
        case Status::out_of_memory: return "Orbit128: out of memory";
        case Status::unsupported_cpu: return "Orbit128: unsupported CPU";
        case Status::cuda_error: return "Orbit128: CUDA error";
        default: return "Orbit128: internal error";
        }
    }
};

// Один объект - одно состояние. Копирование запрещено; перемещение разрешено.
class Rng {
public:
    static Rng fixed(CpuVersion version = CpuVersion::v4, std::uint64_t id = 0,
        std::uint64_t stream_count = 1, std::uint64_t section_size = 1'000'000,
        std::uint64_t seed = 1) {
        CpuStream* state = nullptr;
        check(cpu_create_fixed(&state, version, id, stream_count, section_size, seed));
        return Rng(state);
    }
    static Rng extending(CpuVersion version = CpuVersion::v4, std::uint64_t id = 0,
        std::uint64_t stream_count = 1, std::uint64_t section_size = 1'000'000,
        std::uint64_t seed = 1) {
        CpuStream* state = nullptr;
        check(cpu_create_extending(&state, version, id, stream_count, section_size, seed));
        return Rng(state);
    }
    Rng(const Rng&) = delete;
    Rng& operator=(const Rng&) = delete;
    Rng(Rng&&) noexcept = default;
    Rng& operator=(Rng&&) noexcept = default;

    // Следующее число на [0, 1).
    double operator()() {
        double value = 0;
        check(cpu_next_double(state_.get(), &value));
        return value;
    }
    void fill(double* buffer, std::uint64_t count) {
        check(cpu_fill(state_.get(), buffer, count));
    }
    void discard(Offset128 count) { check(cpu_discard(state_.get(), count)); }
    std::uint64_t remaining() const {
        std::uint64_t value = 0;
        check(cpu_remaining(state_.get(), &value));
        return value;
    }
    Offset128 section_id() const {
        Offset128 value{};
        check(cpu_section_id(state_.get(), &value));
        return value;
    }
private:
    struct Deleter {
        void operator()(CpuStream* state) const noexcept { cpu_destroy(state); }
    };
    std::unique_ptr<CpuStream, Deleter> state_;
    explicit Rng(CpuStream* state) noexcept : state_(state) {}
    static void check(Status status) {
        if (status != Status::ok) throw RngError(status);
    }
};
}
#endif
