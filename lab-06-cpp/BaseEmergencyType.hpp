#pragma once
#include <string>
#include <string_view>
#include <memory>
#include <ostream>

namespace emergency
{
    class Region;
    class BaseEmergencyType
    {
    private:
        std::string m_title{};
        std::string m_category{};
        int m_dangerLevel{ 1 };
        int m_inventoryNumber{};
        inline static int m_lastNumber{ 0 }; 

    public:

        BaseEmergencyType(); 
        BaseEmergencyType(std::string_view title, std::string_view category, int dangerLevel); 
        BaseEmergencyType(const BaseEmergencyType& other);
        BaseEmergencyType(BaseEmergencyType&& other) noexcept; 

        BaseEmergencyType& operator=(const BaseEmergencyType& other);

        BaseEmergencyType& operator=(BaseEmergencyType&& other) noexcept;

        virtual ~BaseEmergencyType();

        virtual int GetEvacuationRadius() const = 0;
        virtual std::unique_ptr<BaseEmergencyType> Clone() const = 0; 

        virtual std::string Describe() const;

        std::string_view GetTitle() const { return m_title; }
        std::string_view GetCategory() const { return m_category; }
        int GetDangerLevel() const { return m_dangerLevel; }
        int GetInventoryNumber() const { return m_inventoryNumber; }

        static int NextInventoryNumber() { return ++m_lastNumber; }

        void SetDangerLevel(int level);
        [[nodiscard]] bool IsHighDanger() const;

        bool HasKeyword(std::string_view keyword) const; 
        std::string GetShortTitle() const;

        void RegisterIn(Region& region) const;

    protected:

        std::string Header() const;
    };

    // Свободная функция, НЕ friend: Describe() — открытый метод.
// Демонстрирует сочетание: статический выбор оператора << +
// динамический выбор виртуального Describe() внутри него.
    inline std::ostream& operator<<(std::ostream& out, const BaseEmergencyType& item) {
        return out << item.Describe();
    }
} // namespace emergency