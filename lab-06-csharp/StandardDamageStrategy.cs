namespace Emergency
{
    public class StandardDamageStrategy : IDamageStrategy
    {
        public double CalculateDamage(double baseDamage)
        {
            return baseDamage;
        }
    }
}