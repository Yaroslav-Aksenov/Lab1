#pragma once

#include <vector>
#include <memory>
#include <string>
#include <string_view>
#include <concepts>
#include "IDamageable.hpp"

namespace emergency {

    // Концепт: тип должен наследовать IDamageable
    template<typename T>
    concept Damageable = std::derived_from<T, IDamageable>;

    // Шаблонный класс: каталог повреждаемых объектов
    template<Damageable T>
    class Catalog {
    private:
        std::string m_name{};
        std::vector<std::unique_ptr<T>> m_items{};

    public:
        explicit Catalog(std::string_view name) : m_name{ name } {}

        void Add(std::unique_ptr<T> item) {
            m_items.push_back(std::move(item));
        }

        [[nodiscard]] std::size_t Size() const {
            return m_items.size();
        }

        T& operator[](std::size_t index) {
            return *m_items.at(index);  // at проверяет границы
        }

        [[nodiscard]] std::size_t CountDestroyed() const {
            std::size_t count = 0;
            for (const auto& item : m_items) {
                if (item->IsDestroyed()) {
                    ++count;
                }
            }
            return count;
        }

        std::vector<std::unique_ptr<T>> ReleaseAll() {
            return std::exchange(m_items, {});  // отдать всё, остаться пустым
        }

        // Шаблонный метод: свой параметр U, помимо T
        template<typename U>
            requires std::derived_from<U, T>
        void TakeAll(Catalog<U>& other) {
            for (auto& item : other.ReleaseAll()) {
                m_items.push_back(std::move(item));
            }
        }

        const std::string& GetName() const {
            return m_name;
        }
    };

} // namespace emergency