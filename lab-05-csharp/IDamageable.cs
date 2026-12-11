using System;
using System.Collections.Generic;
using System.Linq;
using System.Text;
using System.Threading.Tasks;

namespace Emergency
{
    public interface IDamageable
    {
        bool IsDestroyed();
        double DamageLvl();
        void ApplyDamage(double amount);
        void Repair();
        bool CanBeDamaged();
    }
}
