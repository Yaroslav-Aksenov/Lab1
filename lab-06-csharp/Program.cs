using System;
using System.Collections.Generic;
using Emergency;

namespace Emergency
{
    class Program
    {
        // Демонстрация работы через интерфейс
        static void ApplyDamageToAll(List<IDamageable> objects, double baseDamage)
        {
            foreach (var obj in objects)
            {
                if (obj.CanBeDamaged())
                {
                    obj.ApplyDamage(baseDamage);
                    Console.WriteLine($"Применён урон {baseDamage}. Текущий урон: {obj.DamageLvl()}");
                }
                else
                {
                    Console.WriteLine("Объект уже уничтожен");
                }
            }
        }

        static void Main(string[] args)
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;  

            try
            {
                Console.WriteLine("=== Тест класса Rubles ===");
                var fine = new Rubles(10);           // 10 руб.
                var deposit = new Rubles(250, 50);   // 250 руб. 50 коп.
                var total = fine * 12 + deposit;     // 120 + 250,50 = 370,50
                total += new Rubles(0, 99);          // += работает автоматически

                Console.WriteLine($"Итого: {total}");
                Console.WriteLine($"fine < deposit: {fine < deposit}");
                Console.WriteLine($"fine == 10 руб.: {fine == new Rubles(10, 0)}");

                // === Тест перегрузки методов Find ===
                Console.WriteLine("\n=== Тест перегрузки методов Find ===");

                var items = new List<Infrastructure>
                {
                    new Infrastructure("Мост", "Транспорт", 1, 100, new StandardDamageStrategy()),
                    new Infrastructure("Школа", "Социальная", 2, 80, new StandardDamageStrategy())
                };

                var foundByName = Search.Find(items, "Мост");
                var foundByNumber = Search.Find(items, 2);

                Console.WriteLine($"Найдено по названию: {foundByName?.Title ?? "не найдено"}");
                Console.WriteLine($"Найдено по номеру: {foundByNumber?.Title ?? "не найдено"}");

                // === Тест ToString() для иерархии ===
                Console.WriteLine("\n=== Тест ToString() для иерархии ===");
                foreach (var item in items)
                {
                    Console.WriteLine(item);  // автоматически вызывает ToString()
                }

                BaseEmergencyType baseRef = items[0];
                Console.WriteLine($"Через ссылку на базу: {baseRef}");

                // === Тест internal (аналог friend) ===
                Console.WriteLine("\n=== Тест internal (аналог friend) ===");
                Console.WriteLine(Auditor.DescribeFine(fine));

                // === Тест обобщённого метода Percent ===
                Console.WriteLine("\n=== Тест обобщённого метода Percent ===");

                int destroyed = 2;
                int totalCount = 10;
                Console.WriteLine($"Процент уничтоженных (int): {Utils.Percent(destroyed, totalCount)}%");

                double damage = 45.5;
                double maxDurability = 100.0;
                Console.WriteLine($"Процент повреждений (double): {Utils.Percent(damage, maxDurability)}%");
                // Проверка ограничения: Rubles не реализует INumber<Rubles>

                // === Тест обобщённого класса Catalog ===
                Console.WriteLine("\n=== Тест обобщённого класса Catalog ===");

                var infraCatalog = new Catalog<Infrastructure>("Инфраструктура");
                infraCatalog.Add(new Infrastructure("Мост", "Транспорт", 1, 100, new StandardDamageStrategy()));
                infraCatalog.Add(new Infrastructure("Школа", "Социальная", 2, 80, new StandardDamageStrategy()));

                Console.WriteLine($"Каталог: {infraCatalog.Name}");
                Console.WriteLine($"Всего объектов: {infraCatalog.Count}");

                infraCatalog[0].ApplyDamage(100);  // Мост уничтожен
                Console.WriteLine($"Уничтожено: {infraCatalog.CountDestroyed()}");

                for (int i = 0; i < infraCatalog.Count; ++i)
                {
                    Console.WriteLine(infraCatalog[i]);  // через ToString()
                }

                var backupCatalog = new Catalog<Infrastructure>("Резерв");
                backupCatalog.Add(new Infrastructure("Больница", "Медицина", 3, 120, new StandardDamageStrategy()));

                Console.WriteLine("\nДо TakeAll:");
                Console.WriteLine($"infraCatalog: {infraCatalog.Count} объектов");
                Console.WriteLine($"backupCatalog: {backupCatalog.Count} объектов");

                infraCatalog.TakeAll(backupCatalog);

                Console.WriteLine("После TakeAll:");
                Console.WriteLine($"infraCatalog: {infraCatalog.Count} объектов");
                Console.WriteLine($"backupCatalog: {backupCatalog.Count} объектов");
            }
            catch (Exception e)
            {
                Console.WriteLine($"Неожиданная ошибка: {e.Message}");
            }
            finally
            {
                Console.WriteLine("\n=== Программа завершена ===");
            }
        }
    }
}