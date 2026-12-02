#include "Flood.hpp"
#include <iostream>

namespace emergency
{
    Flood::Flood()
        : BaseEmergencyType()
        , m_waterLevel{ 0.0 }
    {
        std::cout << "[Flood] Конструктор по умолчанию\n";
    }

    Flood::Flood(std::string_view title, std::string_view category, int dangerLevel, double waterLevel)
        : BaseEmergencyType{ title, category, dangerLevel }
        , m_waterLevel{ waterLevel }
    {
        std::cout << "[Flood] Создан: " << title << " (уровень воды: " << waterLevel << " м)\n";
    }

    Flood::Flood(const Flood& other)
        : BaseEmergencyType{ other }
        , m_waterLevel{ other.m_waterLevel }
    {
        std::cout << "[Flood] Конструктор копирования: " << GetTitle() << "\n";
    }

    // Конструктор перемещения
    Flood::Flood(Flood&& other) noexcept
        : BaseEmergencyType{ std::move(other) }
        , m_waterLevel{ other.m_waterLevel }
    {
        std::cout << "[Flood] Конструктор перемещения: " << GetTitle() << "\n";
    }

    // присваивания
    Flood& Flood::operator=(const Flood& other)
    {
        if (this == &other)
        {
            return *this;
        }

        BaseEmergencyType::operator=(other);
        m_waterLevel = other.m_waterLevel;

        std::cout << "[Flood] Оператор присваивания: " << GetTitle() << "\n";
        return *this;
    }

    Flood::~Flood()
    {
        std::cout << "[Flood] Уничтожен: " << GetTitle() << "\n";
    }

    int Flood::GetEvacuationRadius() const
    {
        return static_cast<int>(m_waterLevel * 5);
    }

    std::unique_ptr<BaseEmergencyType> Flood::Clone() const
    {
        return std::make_unique<Flood>(*this);
    }

    // Describe() без вызова базового класса 
    std::string Flood::Describe() const
    {
        return "Наводнение \"" + std::string{ GetTitle() } + "\", уровень воды: "
            + std::to_string(m_waterLevel) + " м, радиус эвакуации: "
            + std::to_string(GetEvacuationRadius()) + " км";
    }
} // namespace emergency