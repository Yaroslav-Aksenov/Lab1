#include "Infrastructure.hpp"
#include "DamageException.hpp"
#include <iostream>

namespace emergency {

    Infrastructure::Infrastructure(const std::string& name, const std::string& category,
        int dangerLevel, int maxDurability,
        std::unique_ptr<IDamageStrategy> strategy)
        : BaseEmergencyType(name, category, dangerLevel),
        m_name(name),
        m_damage(0),
        m_maxDurability(maxDurability),
        m_isDestroyed(false),
        m_damageStrategy(std::move(strategy))
    {
    }

    // IDamageable
    bool Infrastructure::IsDestroyed() const {
        return m_isDestroyed;
    }

    double Infrastructure::DamageLvl() const {
        return m_damage;
    }

    void Infrastructure::ApplyDamage(double amount) {
        if (m_isDestroyed) {
            throw DamageException("Нельзя повредить уничтоженный объект: " + m_name);
        }

        double actualDamage = m_damageStrategy->CalculateDamage(amount);
        m_damage += actualDamage;

        if (m_damage >= m_maxDurability) {
            m_damage = m_maxDurability;
            m_isDestroyed = true;
        }
    }

    void Infrastructure::Repair() {
        if (m_damage == 0) {
            throw DamageException("Объект не повреждён, нечего чинить: " + m_name);
        }
        m_damage -= 20;
        if (m_damage < 0) {
            m_damage = 0;
        }
        m_isDestroyed = false;
    }

    bool Infrastructure::CanBeDamaged() const {
        return !m_isDestroyed;
    }

    // BaseEmergencyType
    int Infrastructure::GetEvacuationRadius() const {
        return 0;
    }

    std::unique_ptr<BaseEmergencyType> Infrastructure::Clone() const {
        return std::make_unique<Infrastructure>(*this);
    }

    std::string Infrastructure::Describe() const {
        return "Инфраструктура: " + m_name + ", повреждения: " +
            std::to_string(m_damage) + "/" + std::to_string(m_maxDurability);
    }

    // Конфигурирование
    void Infrastructure::SetDamageStrategy(std::unique_ptr<IDamageStrategy> strategy) {
        m_damageStrategy = std::move(strategy);
    }

    Infrastructure::Infrastructure(const Infrastructure& other)
        : BaseEmergencyType(other.GetTitle(), other.GetCategory(), other.GetDangerLevel()),
        m_name(other.m_name),
        m_damage(other.m_damage),
        m_maxDurability(other.m_maxDurability),
        m_isDestroyed(other.m_isDestroyed),
        m_damageStrategy(nullptr)  
    {
        // Если нужна копия стратегии, можно сделать так:
        // if (other.m_damageStrategy) {
        //     m_damageStrategy = std::make_unique<StandardDamageStrategy>(); // или другая
        // }
    }

} // namespace emergency