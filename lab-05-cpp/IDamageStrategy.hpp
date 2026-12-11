#pragma once
#include "IDamageable.hpp"

namespace emergency {

    class IDamageStrategy {
    public:
        virtual ~IDamageStrategy() = default;
        virtual double CalculateDamage(double baseDamage) const = 0;
    };

} // namespace emergency