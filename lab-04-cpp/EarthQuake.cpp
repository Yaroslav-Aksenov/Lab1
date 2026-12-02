#include "Earthquake.hpp"
#include <iostream>

namespace emergency
{

    Earthquake::Earthquake()
        : BaseEmergencyType()  // вызов конструктора базы
        , m_magnitude{ 0.0 }
    {
        std::cout << "[Earthquake] Конструктор по умолчанию\n";
    }

    // Конструктор с параметрами
    Earthquake::Earthquake(std::string_view title, std::string_view category, int dangerLevel, double magnitude)
        : BaseEmergencyType{ title, category, dangerLevel }  // база
        , m_magnitude{ magnitude }
    {
        std::cout << "[Earthquake] Создан: " << title << " (магнитуда: " << magnitude << ")\n";
    }

    // копирования
    Earthquake::Earthquake(const Earthquake& other)
        : BaseEmergencyType{ other }  // конструктор копирования базы
        , m_magnitude{ other.m_magnitude }
    {
        std::cout << "[Earthquake] Конструктор копирования: " << GetTitle() << "\n";
    }

    //  перемещения
    Earthquake::Earthquake(Earthquake&& other) noexcept
        : BaseEmergencyType{ std::move(other) }  // вызов конструктора перемещения базы
        , m_magnitude{ other.m_magnitude }
    {
        std::cout << "[Earthquake] Конструктор перемещения: " << GetTitle() << "\n";
    }

    // Оператор присваивания копированием
    Earthquake& Earthquake::operator=(const Earthquake& other)
    {
        if (this == &other)
        {
            return *this;  // проверка самоприсваивания (this)
        }

        BaseEmergencyType::operator=(other);  // вызов оператора присваивания базы
        m_magnitude = other.m_magnitude;

        std::cout << "[Earthquake] Оператор присваивания: " << GetTitle() << "\n";
        return *this;  
    }

    Earthquake::~Earthquake()
    {
        std::cout << "[Earthquake] Уничтожен: " << GetTitle() << "\n";
    }

    int Earthquake::GetEvacuationRadius() const
    {

        return static_cast<int>(m_magnitude * 10);
    }

    // Клонирование 
    std::unique_ptr<BaseEmergencyType> Earthquake::Clone() const
    {
        return std::make_unique<Earthquake>(*this);  
    }

    std::string Earthquake::Describe() const
    {
        return BaseEmergencyType::Describe() + ", магнитуда: " + std::to_string(m_magnitude);
    }
} // namespace emergency