using System;

namespace Emergency
{
    public class DamageException : Exception
    {
        public DamageException(string message) : base(message)
        {
        }
    }
}