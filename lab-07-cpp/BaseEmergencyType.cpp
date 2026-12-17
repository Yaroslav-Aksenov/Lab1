#include "BaseEmergencyType.hpp"
#include "Region.hpp"
#include <iostream>

namespace emergency
{
    BaseEmergencyType::BaseEmergencyType()
        : m_inventoryNumber{ NextInventoryNumber() }
    {
        std::cout << "[BaseEmergencyType] Конструктор по умолчанию (инв. номер: "<< m_inventoryNumber << ")\n";
    }

    BaseEmergencyType::BaseEmergencyType(std::string_view title, std::string_view category, int dangerLevel)
        : m_title{ title }
        , m_category{ category }
        , m_dangerLevel{ dangerLevel }
        , m_inventoryNumber{ NextInventoryNumber() }
    {
        std::cout << "[BaseEmergencyType] Создан: " << m_title<< " (инв. номер: " << m_inventoryNumber << ")\n";
    }

    BaseEmergencyType::BaseEmergencyType(const BaseEmergencyType& other)
        : m_title{ other.m_title }
        , m_category{ other.m_category }
        , m_dangerLevel{ other.m_dangerLevel }
        , m_inventoryNumber{ NextInventoryNumber() } 
    {
        std::cout << "[BaseEmergencyType] Конструктор копирования: " << m_title << "\n";
    }

    BaseEmergencyType::BaseEmergencyType(BaseEmergencyType&& other) noexcept
        : m_title{ std::move(other.m_title) }
        , m_category{ std::move(other.m_category) }
        , m_dangerLevel{ other.m_dangerLevel }
        , m_inventoryNumber{ NextInventoryNumber() }
    {
        std::cout << "[BaseEmergencyType] Конструктор перемещения: " << m_title << "\n";
    }

    BaseEmergencyType& BaseEmergencyType::operator=(const BaseEmergencyType& other)
    {

        if (this == &other)
        {
            return *this;
        }

        m_title = other.m_title;
        m_category = other.m_category;
        m_dangerLevel = other.m_dangerLevel;

        std::cout << "[BaseEmergencyType] Оператор присваивания: " << m_title << "\n";
        return *this;
    }

    std::string BaseEmergencyType::Describe() const
    {
        return Header() + ", уровень опасности: " + std::to_string(m_dangerLevel);
    }

    void BaseEmergencyType::SetDangerLevel(int level)
    {
        m_dangerLevel = level;
    }

    [[nodiscard]] bool BaseEmergencyType::IsHighDanger() const
    {
        return m_dangerLevel >= 4;
    }

    std::string BaseEmergencyType::Header() const
    {
        return "ЧС \"" + m_title + "\" [" + m_category + "], инв. номер: "
            + std::to_string(m_inventoryNumber);
    }

    BaseEmergencyType& BaseEmergencyType::operator=(BaseEmergencyType&& other) noexcept
    {

        if (this == &other)
        {
            return *this;
        }

        m_title = std::move(other.m_title);
        m_category = std::move(other.m_category);
        m_dangerLevel = other.m_dangerLevel;

        std::cout << "[BaseEmergencyType] Оператор присваивания перемещением: "
            << m_title << "\n";
        return *this;
    }

    BaseEmergencyType::~BaseEmergencyType()
    {
        std::cout << "[BaseEmergencyType] Уничтожен: " << m_title
            << " (инв. номер: " << m_inventoryNumber << ")\n";
    }

    std::string BaseEmergencyType::GetShortTitle() const
    {
        if (m_title.size() > 5)
        {
            return m_title.substr(0, 5) + "..."; 
        }
        return m_title;
    }
    
    void BaseEmergencyType::RegisterIn(Region& region) const
    {
        // Передаем текущий объект this в метод другого объекта
        region.RegisterEmergency(*this);
    }

    // Пункт 9: Поиск подстроки
    bool BaseEmergencyType::HasKeyword(std::string_view keyword) const
    {
        return m_title.find(keyword) != std::string::npos;
    }

      
} // namespace emergency