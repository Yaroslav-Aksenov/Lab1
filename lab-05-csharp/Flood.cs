namespace Emergency;

public sealed class Flood : BaseEmergencyType  // sealed — запрет наследования 
{
    private double _waterLevel;

    public Flood() : base()
    {
        _waterLevel = 0.0;
        Console.WriteLine("[Flood] Конструктор по умолчанию");
    }

    public Flood(string title, string category, int dangerLevel, double waterLevel)
        : base(title, category, dangerLevel)
    {
        _waterLevel = waterLevel;
        Console.WriteLine($"[Flood] Создан: {title} (уровень воды: {waterLevel} м)");
    }

    public Flood(Flood other) : base(other)
    {
        _waterLevel = other._waterLevel;
        Console.WriteLine($"[Flood] Конструктор копирования: {Title}");
    }

    public Flood ShallowCopy()
    {
        return (Flood)MemberwiseClone();
    }

    public Flood DeepCopy()
    {
        return new Flood(this);
    }

    public override int GetEvacuationRadius()
    {
        return (int)(_waterLevel * 5);
    }

    // Переопределение без вызова базового метода 
    public override string Describe()
    {
        return $"Наводнение \"{Title}\", уровень воды: {_waterLevel} м, радиус эвакуации: {GetEvacuationRadius()} км";
    }

    public double WaterLevel => _waterLevel;
}