namespace Emergency;

// Обобщённый класс: аналог template<Damageable T> class Catalog в C++
// Ограничение where T : IDamageable — аналог концепта Damageable
public class Catalog<T> where T : IDamageable
{
    private readonly string _name;
    private readonly List<T> _items = new();

    public Catalog(string name) => _name = name;

    public string Name => _name;

    public void Add(T item) => _items.Add(item);

    public int Count => _items.Count;

    // Индексатор вместо operator[] из C++
    public T this[int index] => _items[index];

    public int CountDestroyed()
    {
        int count = 0;
        foreach (var item in _items)
        {
            if (!item.CanBeDamaged())  // объект уничтожен
            {
                ++count;
            }
        }
        return count;
    }

    public List<T> ReleaseAll()
    {
        var released = new List<T>(_items);
        _items.Clear();
        return released;
    }

    // Обобщённый метод: свой параметр U, помимо T
    // where U : T — аналог requires std::derived_from<U, T>
    public void TakeAll<U>(Catalog<U> other) where U : T
    {
        _items.AddRange(other.ReleaseAll().Cast<T>());
    }
}