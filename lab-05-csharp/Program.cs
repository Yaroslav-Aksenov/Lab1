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
                // === Раннее и позднее связывание ===
                Console.WriteLine("=== Раннее и позднее связывание ===\n");

                var bridge = new Infrastructure(
                    "Мост", "Транспорт", 3, 100,
                    new StandardDamageStrategy());

                BaseEmergencyType basePtr = bridge;

                // Позднее связывание — виртуальный метод
                Console.WriteLine($"Describe (позднее связывание): {basePtr.Describe()}");

                // Раннее связывание — невиртуальный метод базы
                Console.WriteLine($"Категория (раннее связывание): {basePtr.Category}");

                // === Демонстрация is и as (вместо dynamic_cast) ===
                Console.WriteLine("\n=== Проверка типа (is / as) ===\n");

                // Оператор is — проверка типа
                if (basePtr is IDamageable)
                {
                    Console.WriteLine("Объект реализует IDamageable (проверка через is)");
                }

                // Оператор as — безопасное приведение типа
                IDamageable damageable = basePtr as IDamageable;
                if (damageable != null)
                {
                    Console.WriteLine($"Приведение через as успешно. Урон: {damageable.DamageLvl()}");
                }
                else
                {
                    Console.WriteLine("Приведение через as вернуло null");
                }

                // === Работа через интерфейс ===
                Console.WriteLine("\n=== Работа через интерфейс IDamageable ===\n");

                var school = new Infrastructure(
                    "Школа", "Социальная", 2, 80,
                    new StandardDamageStrategy());

                var objects = new List<IDamageable> { bridge, school };
                ApplyDamageToAll(objects, 30);

                // === Статическое конфигурирование ===
                Console.WriteLine("\n=== Статическое конфигурирование ===\n");

                var hospital = new Infrastructure(
                    "Больница", "Медицина", 4, 120,
                    new CriticalDamageStrategy(2.0));

                Console.WriteLine("Больница создана с критической стратегией (x2)");
                hospital.ApplyDamage(25);
                Console.WriteLine($"Урон после ApplyDamage(25): {hospital.DamageLvl()}");

                // === Динамическое конфигурирование ===
                Console.WriteLine("\n=== Динамическое конфигурирование ===\n");

                Console.WriteLine("Меняем стратегию моста на критическую (x1.5)");
                bridge.SetDamageStrategy(new CriticalDamageStrategy(1.5));
                bridge.ApplyDamage(20);
                Console.WriteLine($"Урон моста после смены стратегии: {bridge.DamageLvl()}");

                // === Сортировка через IComparable ===
                Console.WriteLine("\n=== Сортировка через IComparable ===\n");

                var infrastructures = new List<Infrastructure> { bridge, school, hospital };
                Console.WriteLine("До сортировки:");
                foreach (var obj in infrastructures)
                {
                    Console.WriteLine($"  {obj.Describe()}");
                }

                infrastructures.Sort();

                Console.WriteLine("\nПосле сортировки по уровню урона:");
                foreach (var obj in infrastructures)
                {
                    Console.WriteLine($"  {obj.Describe()}");
                }

                // === Исключения с finally ===
                Console.WriteLine("\n=== Исключения (try/catch/finally) ===\n");

                // Уничтожаем мост
                Console.WriteLine("Уничтожаем мост...");
                while (!bridge.IsDestroyed())
                {
                    bridge.ApplyDamage(50);
                }
                Console.WriteLine($"Мост уничтожен. Урон: {bridge.DamageLvl()}");

                // Пытаемся повредить уничтоженный объект
                Console.WriteLine("\nПытаемся повредить уничтоженный мост:");
                try
                {
                    bridge.ApplyDamage(10);
                }
                catch (DamageException e)
                {
                    Console.WriteLine($"Перехвачено DamageException: {e.Message}");
                }
                finally
                {
                    Console.WriteLine("Блок finally: проверка завершена (выполняется всегда)");
                }

                // Пытаемся починить неповреждённый объект
                Console.WriteLine("\nПытаемся починить неповреждённую школу:");
                try
                {
                    school.Repair();
                }
                catch (DamageException e)
                {
                    Console.WriteLine($"Перехвачено DamageException: {e.Message}");
                }
                finally
                {
                    Console.WriteLine("Блок finally: попытка ремонта завершена");
                }

                // Успешная починка
                Console.WriteLine("\nПовреждаем школу и чиним:");
                school.ApplyDamage(40);
                Console.WriteLine($"Урон школы: {school.DamageLvl()}");
                school.Repair();
                Console.WriteLine($"Урон школы после ремонта: {school.DamageLvl()}");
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