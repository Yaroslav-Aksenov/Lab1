using System.Numerics;

namespace Emergency;

public static class Utils
{
    // Обобщённый метод: аналог шаблонной функции Percent<T> в C++
    // Ограничение INumber<T> разрешает арифметику с любым числовым типом
    public static double Percent<T>(T part, T whole) where T : INumber<T>
    {
        if (whole == T.Zero)
        {
            throw new ArgumentException("Percent: whole == 0");
        }
        return 100.0 * double.CreateChecked(part) / double.CreateChecked(whole);
    }
}