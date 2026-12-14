#pragma once
#include <concepts>
#include <limits>
#include <numbers>

namespace ct_math
{
    template <std::floating_point T>
    constexpr T abs(T x) noexcept {
        return x < T(0) ? -x : x;
    }

    template <std::floating_point T>
    constexpr T fmod(T x, T y) noexcept {
        if (y == T(0)) return std::numeric_limits<T>::quiet_NaN();
        return x - static_cast<long long>(x / y) * y;
    }

    template <std::floating_point T>
    constexpr T exp(T x) noexcept {
        if (x == T(0)) return T(1);
        if (x < T(0)) return T(1) / exp(-x);

        int k = 0;
        while (x > T(1)) {
            x *= T(0.5);
            ++k;
        }

        T sum = T(1);
        T term = T(1);
        for (int n = 1; n < 100; ++n) {
            term *= x / static_cast<T>(n);
            T next_sum = sum + term;
            if (next_sum == sum) break;
            sum = next_sum;
        }

        for (int i = 0; i < k; ++i) {
            sum *= sum;
        }
        return sum;
    }

    template <std::floating_point T>
    constexpr T log(T x) noexcept {
        if (x < T(0)) return std::numeric_limits<T>::quiet_NaN();
        if (x == T(0)) return -std::numeric_limits<T>::infinity();
        if (x == T(1)) return T(0);

        int power_adjust = 0;
        while (x > T(2)) {
            x /= std::numbers::e_v<T>;
            ++power_adjust;
        }
        while (x < T(0.5)) {
            x *= std::numbers::e_v<T>;
            --power_adjust;
        }

        T y = x - T(1);
        for (int i = 0; i < 50; ++i) {
            T ey = exp(y);
            T delta = T(2) * (x - ey) / (x + ey);
            y += delta;
            if (abs(delta) <= std::numeric_limits<T>::epsilon() * abs(y)) break;
        }
        return y + static_cast<T>(power_adjust);
    }

    template <std::floating_point T>
    constexpr T sin(T x) noexcept {
        constexpr T pi = std::numbers::pi_v<T>;
        constexpr T two_pi = T(2) * pi;

        x = fmod(x, two_pi);
        if (x > pi) x -= two_pi;
        if (x < -pi) x += two_pi;

        T sum = x;
        T term = x;
        const T x2 = x * x;

        for (int n = 1; n < 50; ++n) {
            term *= -x2 / static_cast<T>((2 * n) * (2 * n + 1));
            T next_sum = sum + term;
            if (next_sum == sum) break;
            sum = next_sum;
        }
        return sum;
    }

    template <std::floating_point T>
    constexpr T cos(T x) noexcept {
        constexpr T pi = std::numbers::pi_v<T>;
        constexpr T two_pi = T(2) * pi;

        x = fmod(x, two_pi);
        if (x > pi) x -= two_pi;
        if (x < -pi) x += two_pi;

        T sum = T(1);
        T term = T(1);
        const T x2 = x * x;

        for (int n = 1; n < 50; ++n) {
            term *= -x2 / static_cast<T>((2 * n - 1) * (2 * n));
            T next_sum = sum + term;
            if (next_sum == sum) break;
            sum = next_sum;
        }
        return sum;
    }
}
