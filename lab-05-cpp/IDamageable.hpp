#pragma once

class IDamageable
{
public:
	virtual ~IDamageable()=default;

	virtual bool IsDestroyed() const = 0;
	virtual double DamageLvl() const  = 0;
	virtual void ApplyDamage(double amount) = 0;
	virtual void Repair() = 0;
	virtual bool CanBeDamaged()const = 0;
};