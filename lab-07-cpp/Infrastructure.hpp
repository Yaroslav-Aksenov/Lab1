#pragma once
#include "BaseEmergencyType.hpp"
#include "IDamageable.hpp"
#include "IDamageStrategy.hpp"
#include <string>
#include <memory>

namespace emergency {

    class Infrastructure : public BaseEmergencyType, public IDamageable
    {
    private:
        std::string m_name;
        double m_damage;
        int m_maxDurability;
        bool m_isDestroyed;
        std::unique_ptr<IDamageStrategy> m_damageStrategy;

    public:
        Infrastructure(const std::string& name, const std::string& category,
            int dangerLevel, int maxDurability,
            std::unique_ptr<IDamageStrategy> strategy);

        ~Infrastructure() noexcept override = default;
        Infrastructure(const Infrastructure& other);
        Infrastructure& operator=(const Infrastructure&) = delete;
        Infrastructure(Infrastructure&&) noexcept = default;
        Infrastructure& operator=(Infrastructure&&) noexcept = default;

        // IDamageable
        bool IsDestroyed() const override;
        double DamageLvl() const override;
        void ApplyDamage(double amount) override;
        void Repair() override;
        bool CanBeDamaged() const override;

        // BaseEmergencyType
        int GetEvacuationRadius() const override;
        std::unique_ptr<BaseEmergencyType> Clone() const override;
        std::string Describe() const override;

        // Конфигурирование
        void SetDamageStrategy(std::unique_ptr<IDamageStrategy> strategy);
    };

} // namespace emergency