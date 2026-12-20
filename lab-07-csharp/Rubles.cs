namespace Emergency;

public readonly struct Rubles : IEquatable<Rubles>, IComparable<Rubles>
{
    public long Kopecks { get; }

    // Публичный конструктор: рубли + копейки
    public Rubles(long rubles, int kopecks = 0) => Kopecks = rubles * 100 + kopecks;

    // Приватный конструктор: только копейки (для операторов)
    private Rubles(long kopecks, bool _) => Kopecks = kopecks;

    // Арифметика — используем приватный конструктор
    public static Rubles operator +(Rubles left, Rubles right) =>
        new(left.Kopecks + right.Kopecks, true);

    public static Rubles operator *(Rubles price, int count) =>
        new(price.Kopecks * count, true);

    public static Rubles operator *(int count, Rubles price) =>
        new(price.Kopecks * count, true);

    // Сравнения
    public static bool operator ==(Rubles left, Rubles right) =>
        left.Kopecks == right.Kopecks;

    public static bool operator !=(Rubles left, Rubles right) =>
        !(left == right);

    public static bool operator <(Rubles left, Rubles right) =>
        left.Kopecks < right.Kopecks;

    public static bool operator >(Rubles left, Rubles right) =>
        left.Kopecks > right.Kopecks;

    // IEquatable<Rubles>
    public bool Equals(Rubles other) => this == other;

    public override bool Equals(object? obj) =>
        obj is Rubles other && Equals(other);

    public override int GetHashCode() => Kopecks.GetHashCode();

    // IComparable<Rubles>
    public int CompareTo(Rubles other) => Kopecks.CompareTo(other.Kopecks);

    // Вывод
    public override string ToString() =>
        $"{Kopecks / 100},{Kopecks % 100:D2} руб.";
}