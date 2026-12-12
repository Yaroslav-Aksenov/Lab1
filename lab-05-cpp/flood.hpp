#pragma once
#include "BaseEmergencyType.hpp"

namespace emergency
{
    class Flood final : public BaseEmergencyType  // final нельзя наследоваться
    {
    private:
        double m_waterLevel{};  

    public:
        Flood();
        Flood(std::string_view title, std::string_view category, int dangerLevel, double waterLevel);
        Flood(const Flood& other);
        Flood(Flood&& other) noexcept;

        Flood& operator=(const Flood& other);

        ~Flood() override;

        int GetEvacuationRadius() const override;
        std::unique_ptr<BaseEmergencyType> Clone() const override;

        // Переопределение Describe() без вызова базы 
        std::string Describe() const override;

        double GetWaterLevel() const { return m_waterLevel; }
    };
} // namespace emergency