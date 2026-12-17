namespace Emergency;

// Аналог friend из C++: в C# вместо дружественных функций — internal.
// Поле с internal доступно всем классам той же сборки, но не снаружи.
public class Auditor
{
    public static string DescribeFine(Rubles fine)
    {
        return $"Штраф: {fine} ({fine.Kopecks} копеек)";
    }
}