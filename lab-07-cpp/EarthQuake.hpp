#pragma once
#include "BaseEmergencyType.hpp"

namespace emergency
{
    class Earthquake : public BaseEmergencyType
    {
    private:
        double m_magnitude{};  

    public:
        Earthquake();  
        Earthquake(std::string_view title, std::string_view category, int dangerLevel, double magnitude);
        Earthquake(const Earthquake& other); 
        Earthquake(Earthquake&& other) noexcept;  

        Earthquake& operator=(const Earthquake& other);

        ~Earthquake() override;

        int GetEvacuationRadius() const override;
        std::unique_ptr<BaseEmergencyType> Clone() const override;

        std::string Describe() const override;

        double GetMagnitude() const { return m_magnitude; }
    };
} // namespace emergency