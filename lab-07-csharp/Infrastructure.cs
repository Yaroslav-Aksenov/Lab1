using System;

namespace Emergency
{
    public class Infrastructure : BaseEmergencyType, IDamageable, IComparable<Infrastructure>
    {
        private string _name;
        private double _damage;
        private int _maxDurability;
        private bool _isDestroyed;
        private IDamageStrategy _damageStrategy;

        public Infrastructure(string name, string category, int dangerLevel, int maxDurability, IDamageStrategy strategy)
            : base(name, category, dangerLevel)
        {
            _name = name;
            _damage = 0;
            _maxDurability = maxDurability;
            _isDestroyed = false;
            _damageStrategy = strategy;
        }

        // IDamageable
        public bool IsDestroyed() => _isDestroyed;

        public double DamageLvl() => _damage;

        public void ApplyDamage(double amount)
        {
            if (_isDestroyed)
                throw new DamageException($"Нельзя повредить уничтоженный объект: {_name}");

            double actualDamage = _damageStrategy.CalculateDamage(amount);
            _damage += actualDamage;

            if (_damage >= _maxDurability)
            {
                _damage = _maxDurability;
                _isDestroyed = true;
            }
        }

        public void Repair()
        {
            if (_damage == 0)
                throw new DamageException($"Объект не повреждён, нечего чинить: {_name}");

            _damage -= 20;
            if (_damage < 0)
                _damage = 0;
            _isDestroyed = false;
        }

        public bool CanBeDamaged() => !_isDestroyed;

        // BaseEmergencyType
        public override int GetEvacuationRadius() => 0;

        public override BaseEmergencyType Clone()
        {
            var clone = new Infrastructure(_name, Category, DangerLevel, _maxDurability, _damageStrategy);
            clone._damage = _damage;
            clone._isDestroyed = _isDestroyed;
            return clone;
        }

        public override string Describe()
        {
            return $"Инфраструктура: {_name}, повреждения: {_damage}/{_maxDurability}";
        }

        // Конфигурирование
        public void SetDamageStrategy(IDamageStrategy strategy)
        {
            _damageStrategy = strategy;
        }

        // IComparable для сортировки
        public int CompareTo(Infrastructure other)
        {
            if (other == null) return 1;
            return _damage.CompareTo(other._damage);
        }
    }
}