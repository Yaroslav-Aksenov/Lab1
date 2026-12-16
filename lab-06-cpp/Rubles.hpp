#pragma once

#include <iostream>
#include <iomanip>

namespace emergency {

    class Rubles {
    private:
        long long m_kopecks{ 0 };  // храним всё в копейках

    public:
        Rubles() = default;

        explicit Rubles(long long rubles, int kopecks = 0)
            : m_kopecks{ rubles * 100 + kopecks } {
        }

        // Составное присваивание - метод (меняет сам объект)
        Rubles& operator+=(Rubles other) {
            m_kopecks += other.m_kopecks;
            return *this;
        }

        // Все 6 сравнений одной строкой (C++20)
        auto operator<=>(const Rubles&) const = default;

        // Бинарный + — свободная функция (оба операнда равноправны)
        friend Rubles operator+(Rubles left, Rubles right) {
            left += right;
            return left;
        }

        // Умножение: сумма * число
        friend Rubles operator*(Rubles price, int count) {
            price.m_kopecks *= count;
            return price;
        }

        // Умножение: число * сумма (чтобы работало 3 * fine)
        friend Rubles operator*(int count, Rubles price) {
            return price * count;
        }

        // Вывод в поток — friend, потому что нужен доступ к m_kopecks
        friend std::ostream& operator<<(std::ostream& out, Rubles money) {
            out << money.m_kopecks / 100 << ","
                << std::setw(2) << std::setfill('0')
                << money.m_kopecks % 100
                << std::setfill(' ') << " руб.";
            return out;
        }
    };

} // namespace emergency