namespace Emergency;


public abstract class BaseEmergencyType
{
    private string _title = string.Empty;
    private string _category = string.Empty;
    private int _dangerLevel = 1;
    private readonly int _inventoryNumber;

    // Статическое поле одно на все объекты 
    private static int _lastNumber;


    protected BaseEmergencyType(string title, string category, int dangerLevel)
    {
        _title = title;
        _category = category;
        _dangerLevel = dangerLevel;
        _inventoryNumber = NextInventoryNumber();
        Console.WriteLine($"[BaseEmergencyType] Создан: {_title} (инв. номер: {_inventoryNumber})");
    }

    // Конструктор для наследников
    protected BaseEmergencyType()
    {
        _inventoryNumber = NextInventoryNumber();
        Console.WriteLine($"[BaseEmergencyType] Конструктор по умолчанию (инв. номер: {_inventoryNumber})");
    }

    // Конструктор копирования 
    protected BaseEmergencyType(BaseEmergencyType other)
    {
        _title = other._title;
        _category = other._category;
        _dangerLevel = other._dangerLevel;
        _inventoryNumber = NextInventoryNumber(); 
        Console.WriteLine($"[BaseEmergencyType] Конструктор копирования: {_title}");
    }


    // Чисто виртуальный метод 
    public abstract int GetEvacuationRadius();

    // Виртуальный метод 
    public virtual string Describe()
    {
        return Header() + $", уровень опасности: {_dangerLevel}";
    }

    // Свойства 
    public string Title => _title;
    public string Category => _category;
    public int DangerLevel => _dangerLevel;
    public int InventoryNumber => _inventoryNumber;

    // Статический метод 
    public static int NextInventoryNumber()
    {
        return ++_lastNumber;
    }

    // Protected метод 
    protected string Header()
    {
        return $"ЧС \"{_title}\" [{_category}], инв. номер: {_inventoryNumber}";
    }

    // обработка строк
    public bool HasKeyword(string keyword)
    {
        return _title.Contains(keyword); // поиск подстроки
    }

    public string GetShortTitle()
    {
        if (_title.Length > 5)
        {
            return _title.Substring(0, 5) + "..."; // выделение подстроки
        }
        return _title;
    }

    // Пункт 10: передача this другому объекту
    public void RegisterIn(Region region)
    {
        region.RegisterEmergency(this); // передаём текущий объект
    }

    //  сравнение по содержимому (Equals + GetHashCode)
    public override bool Equals(object? obj)
    {
        if (obj is BaseEmergencyType other)
        {
            return _title == other._title &&
                   _category == other._category &&
                   _dangerLevel == other._dangerLevel;
        }
        return false;
    }

    public override int GetHashCode()
    {
        return HashCode.Combine(_title, _category, _dangerLevel);
    }

    public override string ToString()
    {
        return Describe();
    }

    public virtual BaseEmergencyType Clone()
    {
        return (BaseEmergencyType)this.MemberwiseClone();
    }
}