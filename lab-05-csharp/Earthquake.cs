namespace Emergency;

public class Earthquake : BaseEmergencyType
{
    private double _magnitude;

    public Earthquake() : base()
    {
        _magnitude = 0.0;
        Console.WriteLine("[Earthquake] Конструктор по умолчанию");
    }

    public Earthquake(string title, string category, int dangerLevel, double magnitude)
        : base(title, category, dangerLevel)  // вызов конструктора базы
    {
        _magnitude = magnitude;
        Console.WriteLine($"[Earthquake] Создан: {title} (магнитуда: {magnitude})");
    }

    // Конструктор копирования (глубокая копия)
    public Earthquake(Earthquake other) : base(other)
    {
        _magnitude = other._magnitude;
        Console.WriteLine($"[Earthquake] Конструктор копирования: {Title}");
    }

    // Поверхностная копия через MemberwiseClone() 
    public Earthquake ShallowCopy()
    {
        return (Earthquake)MemberwiseClone();
    }

    // Глубокая копия
    public Earthquake DeepCopy()
    {
        return new Earthquake(this);
    }

    // Реализация абстрактного метода
    public override int GetEvacuationRadius()
    {
        return (int)(_magnitude * 10);
    }

    // Переопределение С вызовом базового метода 
    public override string Describe()
    {
        return base.Describe() + $", магнитуда: {_magnitude}";
    }

    public double Magnitude => _magnitude;
}