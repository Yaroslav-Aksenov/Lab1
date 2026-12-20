using System;
using System.Collections.Generic;
using System.Linq;
using Emergency;

namespace Emergency
{


    // Структура «отчёт» (аналог Report)
    public class Report
    {
        public string Region { get; set; } = "";
        public string Incident { get; set; } = "";
        public int DaysSince { get; set; }
        public bool Resolved { get; set; }
    }

    // Абстрактный record для способа оплаты (аналог std::variant)
    public abstract record Payment;
    public record CashPayment(Rubles Amount) : Payment;
    public record CardPayment(Rubles Amount, string LastDigits) : Payment;
    public record Waiver(string Reason) : Payment;

    // Класс с захватом this (аналог ReportRegistry)
    public class ReportRegistry
    {
        private int _graceDays = 3;
        private readonly List<Report> _reports = new();

        public void Add(Report r) => _reports.Add(r);

        public int CountDebtors() =>
            _reports.Count(r => r.DaysSince > _graceDays);

        public void SetGraceDays(int days) => _graceDays = days;
    }

    // Класс с полем Func<> (аналог FineCalculator)
    public class FineCalculator
    {
        private Func<int, Rubles> _policy;

        public FineCalculator(Func<int, Rubles> policy)
        {
            _policy = policy ?? throw new ArgumentNullException(nameof(policy));
        }

        public void SetPolicy(Func<int, Rubles> policy)
        {
            _policy = policy ?? throw new ArgumentNullException(nameof(policy));
        }

        public Rubles FineFor(int overdueDays) => _policy(overdueDays);
    }

    // Main

    class Program
    {
        static void Main(string[] args)
        {
            Console.OutputEncoding = System.Text.Encoding.UTF8;

            // === ШАГ 1. КОНТЕЙНЕРЫ ===

            // 1.1 List<T>: реестр ЧС — база + производные
            var emergencyRegistry = new List<BaseEmergencyType>
            {
                new Infrastructure("Мост", "Транспорт", 1, 100, new StandardDamageStrategy()),
                new Earthquake("Землетрясение", "Сейсмика", 3, 6.8),
                new Flood("Подтопление", "Гидрология", 2, 1.4),
                new Infrastructure("Школа №5", "Социальная", 2, 80, new StandardDamageStrategy())
            };

            Console.WriteLine("=== Реестр ЧС (List<T>, база + производные) ===");
            foreach (var item in emergencyRegistry)
            {
                Console.WriteLine(item);  // ToString() -> Describe()
            }

            // 1.2 Массив: штраф в день по категории
            var dailyFine = new[] { new Rubles(10), new Rubles(5), new Rubles(0) };

            Console.WriteLine("\n=== Штраф в день (массив) ===");
            for (int i = 0; i < dailyFine.Length; i++)
            {
                Console.WriteLine($"Категория {i}: {dailyFine[i]}");
            }

            // 1.3 LinkedList<T>: очередь эвакуации
            var evacQueue = new LinkedList<string>(new[] { "Центральный", "Заводской", "Ленинский" });

            Console.WriteLine("\n=== Очередь эвакуации (LinkedList<T>) ===");
            foreach (var district in evacQueue)
            {
                Console.WriteLine(district);
            }

            // 1.4 SortedDictionary: штрафы по районам (обход по алфавиту)
            var regionFines = new SortedDictionary<string, Rubles>
            {
                { "Заводской", new Rubles(120) },
                { "Центральный", new Rubles(30) }
            };
            regionFines["Ленинский"] = new Rubles(15);

            Console.WriteLine("\n=== Штрафы по районам (SortedDictionary) ===");
            foreach (var (region, fine) in regionFines)
            {
                Console.WriteLine($"{region}: {fine}");
            }

            // 1.5 Span<T>: одна функция для массива и списка
            Rubles TotalFine(ReadOnlySpan<Rubles> amounts)
            {
                var sum = new Rubles(0);
                foreach (var amount in amounts)
                {
                    sum += amount;
                }
                return sum;
            }

            Console.WriteLine("\n=== Span<T>: суммы ===");
            Console.WriteLine($"Сумма по категориям: {TotalFine(dailyFine)}");
            var extra = new List<Rubles> { new Rubles(40), new Rubles(60) };
            Console.WriteLine($"Сумма из списка: {TotalFine(extra.ToArray())}");
            Console.WriteLine($"Первые два из списка: {TotalFine(extra.GetRange(0, 2).ToArray())}");

            //АЛГОРИТМЫ (LINQ) 

            var reports = new List<Report>
            {
                new Report { Region = "Центральный", Incident = "Пожар", DaysSince = 0, Resolved = true },
                new Report { Region = "Заводской", Incident = "Разлив химикатов", DaysSince = 12, Resolved = false },
                new Report { Region = "Ленинский", Incident = "Наводнение", DaysSince = 40, Resolved = false },
                new Report { Region = "Октябрьский", Incident = "Обрушение", DaysSince = 2, Resolved = false }
            };

            // 2.1 Sort: сортировка по дню просрочки
            Console.WriteLine("\n=== 2.1 Sort: по дню просрочки ===");
            reports.Sort((a, b) => a.DaysSince.CompareTo(b.DaysSince));
            foreach (var r in reports)
            {
                Console.WriteLine($"{r.Region}: {r.DaysSince} дней");
            }

            // 2.2 Find: поиск по району
            Console.WriteLine("\n=== 2.2 Find: поиск по району ===");
            var found = reports.Find(r => r.Region == "Заводской");
            if (found != null)
            {
                Console.WriteLine($"Найдено: {found.Incident} ({found.DaysSince} дней)");
            }

            // 2.3 MaxBy: максимальная просрочка
            Console.WriteLine("\n=== 2.3 MaxBy: максимальная просрочка ===");
            var mostLate = reports.MaxBy(r => r.DaysSince);
            Console.WriteLine($"Максимальная просрочка: {mostLate.Region} ({mostLate.DaysSince} дней)");

            // 2.4 Where: незакрытые отчёты
            Console.WriteLine("\n=== 2.4 Where: незакрытые отчёты ===");
            var unresolved = reports.Where(r => !r.Resolved).ToList();
            Console.WriteLine($"Незакрытых: {unresolved.Count}");

            // 2.5 RemoveAll: удаление закрытых
            Console.WriteLine("\n=== 2.5 RemoveAll: удаление закрытых ===");
            reports.RemoveAll(r => r.Resolved);
            Console.WriteLine($"Осталось отчётов: {reports.Count}");

            // 2.6 Select: штрафы по отчётам
            Console.WriteLine("\n=== 2.6 Select: штрафы по отчётам ===");
            var fines = reports.Select(r => new Rubles(10) * r.DaysSince).ToList();
            Console.WriteLine($"Сумма штрафов: {TotalFine(fines.ToArray())}");

            // 2.7 Where (ленивый): должники >10 дней
            Console.WriteLine("\n=== 2.7 Where: должники >10 дней ===");
            var debtors = reports.Where(r => r.DaysSince > 10).Select(r => r.Region);
            foreach (var name in debtors)
            {
                Console.WriteLine(name);
            }

            // 2.8 Any: должники >30 дней
            Console.WriteLine("\n=== 2.8 Any: должники >30 дней ===");
            bool callNeeded = reports.Any(r => r.DaysSince > 30);
            Console.WriteLine($"Нужно звонить: {callNeeded}");

            // ABSTRACT RECORD + SWITCH (std::variant) 

            var payments = new List<Payment>
            {
                new CashPayment(new Rubles(120)),
                new CardPayment(new Rubles(400), "4421"),
                new Waiver("сотрудник"),
                new CashPayment(new Rubles(50))
            };

            Console.WriteLine("\n=== 3.1 Switch: обработка платежей ===");
            foreach (var payment in payments)
            {
                string text = payment switch
                {
                    CashPayment cash => $"Наличными: {cash.Amount}",
                    CardPayment card => $"Картой *{card.LastDigits}: {card.Amount}",
                    Waiver waiver => $"Списан: {waiver.Reason}",
                    _ => throw new ArgumentOutOfRangeException(nameof(payment))
                };
                Console.WriteLine(text);
            }

            Console.WriteLine("\n=== 3.2 Сумма оплаченных ===");
            var paid = new Rubles(0);
            foreach (var payment in payments)
            {
                if (payment is CashPayment cash) paid += cash.Amount;
                else if (payment is CardPayment card) paid += card.Amount;
                // Waiver без суммы — пропускаем
            }
            Console.WriteLine($"Всего оплачено: {paid}");

            //ЗАХВАТ ЛЯМБД

            Console.WriteLine("\n=== 4.1 Захват в C# (всегда по ссылке) ===");
            int limit = 10;
            Func<Report, bool> isDebtor = r => r.DaysSince > limit;

            Console.WriteLine($"limit = 10: {reports.Count(isDebtor)} отчётов");
            limit = 30;
            Console.WriteLine($"limit = 30: {reports.Count(isDebtor)} отчётов (изменилось!)");

            Console.WriteLine("\n=== 4.2 Метод класса ReportRegistry ===");
            var reportRegistry = new ReportRegistry();
            reportRegistry.Add(new Report { Region = "Центральный", Incident = "Пожар", DaysSince = 0, Resolved = true });
            reportRegistry.Add(new Report { Region = "Заводской", Incident = "Разлив", DaysSince = 12, Resolved = false });
            reportRegistry.Add(new Report { Region = "Ленинский", Incident = "Наводнение", DaysSince = 40, Resolved = false });
            reportRegistry.Add(new Report { Region = "Октябрьский", Incident = "Обрушение", DaysSince = 2, Resolved = false });

            Console.WriteLine($"Льготные дни 3: должников {reportRegistry.CountDebtors()}");
            reportRegistry.SetGraceDays(20);
            Console.WriteLine($"Льготные дни 20: должников {reportRegistry.CountDebtors()}");

            // FUNC<> В ПОЛЕ 

            Console.WriteLine("\n=== 5.1 Func<> в поле ===");
            var calculator = new FineCalculator(days => new Rubles(10) * days);
            Console.WriteLine($"Обычное (10 руб/день): 12д={calculator.FineFor(12)}, 40д={calculator.FineFor(40)}");

            calculator.SetPolicy(days =>
            {
                var fine = new Rubles(5) * days;
                var cap = new Rubles(100);
                return fine < cap ? fine : cap;
            });
            Console.WriteLine($"Студенческое (5 руб/день, макс 100): 12д={calculator.FineFor(12)}, 40д={calculator.FineFor(40)}");

            // === ШАГ 6. ОБОБЩЁННЫЙ МЕТОД (вместо обобщённой лямбды) ===

            Console.WriteLine("\n=== 6.1 Обобщённый метод PrintAll ===");
            Console.Write("List<Rubles>: ");
            PrintAll(fines);
            Console.Write("LinkedList<string>: ");
            PrintAll(evacQueue);

            Console.WriteLine("\n=== Программа завершена ===");
        }

        // Обобщённый метод (в C# нет обобщённых лямбд)
        static void PrintAll<T>(IEnumerable<T> collection)
        {
            foreach (var element in collection)
            {
                Console.Write($"{element}; ");
            }
            Console.WriteLine();
        }
    }
}