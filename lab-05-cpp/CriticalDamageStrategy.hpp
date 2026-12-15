#pragma once
#include "IDamageStrategy.hpp"

namespace emergency {

    class CriticalDamageStrategy : public IDamageStrategy {
    private:
        double m_multiplier;
    public:
        explicit CriticalDamageStrategy(double multiplier) : m_multiplier(multiplier) {}

        double CalculateDamage(double baseDamage) const override {
            return baseDamage * m_multiplier;  // Урон умножается на коэффициент
        }
    };

} // namespace emergency