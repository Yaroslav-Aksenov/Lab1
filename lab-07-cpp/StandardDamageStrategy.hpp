#pragma once
#include "IDamageStrategy.hpp"

namespace emergency {

    class StandardDamageStrategy : public IDamageStrategy {
    public:
        double CalculateDamage(double baseDamage) const override {
            return baseDamage;  // Урон без изменений
        }
    };

} // namespace emergency