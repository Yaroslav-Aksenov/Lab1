using Emergency;

// массив объектов разных наследников
Console.WriteLine(" 1. Создание объектов ");
var moscow = new Region("Москва", "77", 12000000);

var emergencies = new List<BaseEmergencyType>
{
    new Earthquake("Землетрясение в Камчатке", "Природное", 5, 7.2),
    new Flood("Наводнение в Сочи", "Природное", 4, 3.5)
};

Console.WriteLine("\n 2. Работа через базовый класс (пункт 12) ");
foreach (var item in emergencies)
{
    Console.WriteLine(item.Describe());
    Console.WriteLine($"Радиус эвакуации: {item.GetEvacuationRadius()} км");
}

Console.WriteLine("\n 3. Обработка строк (пункт 9) ");
var quake = emergencies[0];
Console.WriteLine($"Название: {quake.Title}");
Console.WriteLine($"Содержит 'Камчатка': {(quake.HasKeyword("Камчатка") ? "да" : "нет")}");
Console.WriteLine($"Содержит 'пожар': {(quake.HasKeyword("пожар") ? "да" : "нет")}");
Console.WriteLine($"Короткое название: {quake.GetShortTitle()}");

Console.WriteLine("\n 4. Передача this (пункт 10) ");
emergencies[0].RegisterIn(moscow);

Console.WriteLine("\n 5. Поверхностная и глубокая копия (пункт 7) ");
var original = new Earthquake("Оригинал", "Природное", 3, 4.0);
var shallow = original.ShallowCopy();
var deep = original.DeepCopy();

Console.WriteLine($"Оригинал: {original.Describe()}");
Console.WriteLine($"Поверхностная копия: {shallow.Describe()}");
Console.WriteLine($"Глубокая копия: {deep.Describe()}");

Console.WriteLine("\n 6. Сравнение по содержимому ");
var eq1 = new Earthquake("Тест", "Природное", 3, 4.0);
var eq2 = new Earthquake("Тест", "Природное", 3, 4.0);
Console.WriteLine($"eq1.Equals(eq2): {eq1.Equals(eq2)}");  // True =одинаковое содержимое
Console.WriteLine($"eq1 == eq2: {ReferenceEquals(eq1, eq2)}");  // False = разные объекты

Console.WriteLine("\n 7. Статические инвентарные номера (пункт 11) ");
var eq3 = new Earthquake("Третье", "Природное", 2, 2.0);
var fl1 = new Flood("Новое наводнение", "Природное", 3, 1.5);
Console.WriteLine($"Инв. номер eq3: {eq3.InventoryNumber}");
Console.WriteLine($"Инв. номер fl1: {fl1.InventoryNumber}");

Console.WriteLine("\n Конец программы ");