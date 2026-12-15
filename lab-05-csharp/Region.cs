namespace Emergency;

public class Region
{
    private string _name = string.Empty;
    private string _code = string.Empty;
    private int _population;

    public Region(string name, string code, int population)
    {
        _name = name;
        _code = code;
        _population = population;
        Console.WriteLine($"[Region] Создан: {_name}");
    }

    public Region()
    {
        _name = "Неизвестный";
        _code = "00";
        _population = 0;
        Console.WriteLine("[Region] Создан пустой регион");
    }

    public string Name => _name;
    public string Code => _code;
    public int Population => _population;

    //  принять объект ЧС
    public void RegisterEmergency(BaseEmergencyType emergency)
    {
        Console.WriteLine($"[Region] {_name} зарегистрировал ЧС: {emergency.Title}");
    }

    public override string ToString()
    {
        return $"Регион: {_name} (код: {_code}, население: {_population})";
    }
}