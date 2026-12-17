namespace Emergency
{
    public class CriticalDamageStrategy : IDamageStrategy
    {
        private double _multiplier;

        public CriticalDamageStrategy(double multiplier)
        {
            _multiplier = multiplier;
        }

        public double CalculateDamage(double baseDamage)
        {
            return baseDamage * _multiplier;
        }
    }
}