#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <string_view>
#include <array>
#include <list>
#include <map>
#include <span>
#include <algorithm>
#include <ranges>
#include <variant>
#include <functional>
#include <windows.h>

#include "Rubles.hpp"
#include "Search.hpp"
#include "Utils.hpp"
#include "Catalog.hpp"
#include "BaseEmergencyType.hpp"
#include "Infrastructure.hpp"
#include "EarthQuake.hpp"
#include "Flood.hpp"
#include "StandardDamageStrategy.hpp"

using namespace emergency;


// Простая структура «отчёт» 
struct Report
{
    std::string region{};     // район
    std::string incident{};   // что произошло
    int daysSince{ 0 };       // дней с регистрации
    bool resolved{ false };   // закрыт ли
};

// Варианты способа оплаты штрафа (std::variant)
struct CashPayment { Rubles amount{}; };
struct CardPayment { Rubles amount{}; std::string lastDigits{}; };
struct Waiver { std::string reason{}; };

using Payment = std::variant<CashPayment, CardPayment, Waiver>;

// Шаблон-помощник для std::visit: собирает лямбды в один объект
template<typename... Handlers>
struct Overloaded : Handlers...
{
    using Handlers::operator()...;
};

// Класс с захватом [this]
class ReportRegistry
{
private:
    int m_graceDays{ 3 };
    std::vector<Report> m_reports{};

public:
    void Add(Report r) { m_reports.push_back(std::move(r)); }

    [[nodiscard]] long long CountDebtors() const
    {
        return std::ranges::count_if(m_reports, [this](const Report& r) {
            return r.daysSince > m_graceDays;   
            });
    }

    void SetGraceDays(int days) { m_graceDays = days; }
};

// Класс с полем std::function (поведение в поле)
class FineCalculator
{
private:
    std::function<Rubles(int)> m_policy{};

public:
    explicit FineCalculator(std::function<Rubles(int)> policy)
        : m_policy{ std::move(policy) } {
    }

    void SetPolicy(std::function<Rubles(int)> policy)
    {
        m_policy = std::move(policy);
    }

    [[nodiscard]] Rubles FineFor(int overdueDays) const
    {
        return m_policy(overdueDays);
    }
};

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    //  КОНТЕЙНЕРЫ 

    // 1.1 vector: реестр ЧС — база + производные
    std::vector<std::unique_ptr<BaseEmergencyType>> emergencyRegistry;
    emergencyRegistry.push_back(std::make_unique<Infrastructure>(
        "Мост", "Транспорт", 1, 100, std::make_unique<StandardDamageStrategy>()));
    emergencyRegistry.push_back(std::make_unique<Earthquake>(
        "Землетрясение", "Сейсмика", 3, 6.8));
    emergencyRegistry.push_back(std::make_unique<Flood>(
        "Подтопление", "Гидрология", 2, 1.4));
    emergencyRegistry.push_back(std::make_unique<Infrastructure>(
        "Школа №5", "Социальная", 2, 80, std::make_unique<StandardDamageStrategy>()));

    std::cout << "=== Реестр ЧС (vector, база + производные) ===\n";
    for (const auto& item : emergencyRegistry) {
        std::cout << *item << "\n";   // operator<< -> виртуальный Describe()
    }

    // 1.2 array: штраф в день по категории
    enum class FineCategory { eCivilian, eVolunteer, eStaff };
    const std::array<Rubles, 3> DAILY_FINE{ Rubles{ 10 }, Rubles{ 5 }, Rubles{ 0 } };

    std::cout << "\n=== Штраф в день (array) ===\n";
    for (std::size_t i = 0; i < DAILY_FINE.size(); ++i) {
        std::cout << "Категория " << i << ": " << DAILY_FINE[i] << "\n";
    }

    // 1.3 list: очередь эвакуации
    std::list<std::string> evacQueue{ "Центральный", "Заводской", "Ленинский" };

    std::cout << "\n=== Очередь эвакуации (list) ===\n";
    for (const auto& district : evacQueue) {
        std::cout << district << "\n";
    }

    // 1.4 map: штрафы по районам (обход по алфавиту)
    std::map<std::string, Rubles> regionFines{
        { "Заводской", Rubles{ 120 } },
        { "Центральный", Rubles{ 30 } },
    };
    regionFines["Ленинский"] += Rubles{ 15 };

    std::cout << "\n=== Штрафы по районам (map) ===\n";
    for (const auto& [region, fine] : regionFines) {
        std::cout << region << ": " << fine << "\n";
    }

    // 1.5 span: одна функция для array и vector
    auto totalFine = [](std::span<const Rubles> amounts) -> Rubles {
        Rubles sum{};
        for (const Rubles a : amounts) {
            sum += a;
        }
        return sum;
        };

    std::cout << "\n=== span: суммы ===\n";
    std::cout << "Сумма по категориям: " << totalFine(DAILY_FINE) << "\n";
    std::vector<Rubles> extra{ Rubles{ 40 }, Rubles{ 60 } };
    std::cout << "Сумма из вектора: " << totalFine(extra) << "\n";
    std::cout << "Первые два из вектора: "
        << totalFine(std::span{ extra }.first(2)) << "\n";

    // АЛГОРИТМЫ

    std::vector<Report> reports{
        { "Центральный", "Пожар", 0, true },
        { "Заводской", "Разлив химикатов", 12, false },
        { "Ленинский", "Наводнение", 40, false },
        { "Октябрьский", "Обрушение", 2, false },
    };

    std::cout << "\n=== 2.3 sort: по дню просрочки ===\n";
    std::ranges::sort(reports, [](const Report& l, const Report& r) {
        return l.daysSince < r.daysSince;
        });
    for (const auto& r : reports) {
        std::cout << r.region << ": " << r.daysSince << " дней\n";
    }

    std::cout << "\n=== 2.4 find_if: поиск по району ===\n";
    auto found = std::ranges::find_if(reports, [](const Report& r) {
        return r.region == "Заводской";
        });
    if (found != reports.end()) {
        std::cout << "Найдено: " << found->incident
            << " (" << found->daysSince << " дней)\n";
    }

    std::cout << "\n=== 2.5 max_element: максимальная просрочка ===\n";
    auto mostLate = std::ranges::max_element(reports, {}, &Report::daysSince);
    std::cout << "Максимальная просрочка: " << mostLate->region
        << " (" << mostLate->daysSince << " дней)\n";

    std::cout << "\n=== 2.6 copy_if: незакрытые отчёты ===\n";
    std::vector<Report> unresolved;
    std::ranges::copy_if(reports, std::back_inserter(unresolved),
        [](const Report& r) { return !r.resolved; });
    std::cout << "Незакрытых: " << unresolved.size() << "\n";

    std::cout << "\n=== 2.7 erase_if: удаление закрытых ===\n";
    std::erase_if(reports, [](const Report& r) { return r.resolved; });
    std::cout << "Осталось отчётов: " << reports.size() << "\n";

    std::cout << "\n=== 2.8 transform: штрафы по отчётам ===\n";
    std::vector<Rubles> fines;
    std::ranges::transform(reports, std::back_inserter(fines),
        [](const Report& r) -> Rubles { return Rubles{ 10 } *r.daysSince; });
    std::cout << "Сумма штрафов: " << totalFine(fines) << "\n";

    std::cout << "\n=== 2.9 views::filter: должники >10 дней ===\n";
    auto debtors = reports
        | std::views::filter([](const Report& r) { return r.daysSince > 10; })
        | std::views::transform([](const Report& r) { return r.region; });
    for (const auto& name : debtors) {
        std::cout << name << "\n";
    }

    std::cout << "\n=== 2.10 any_of: должники >30 дней ===\n";
    bool callNeeded = std::ranges::any_of(reports,
        [](const Report& r) { return r.daysSince > 30; });
    std::cout << "Нужно звонить: " << std::boolalpha << callNeeded << "\n";

    // STD::VARIANT

    std::vector<Payment> payments{
        CashPayment{ Rubles{ 120 } },
        CardPayment{ Rubles{ 400 }, "4421" },
        Waiver{ "сотрудник" },
        CashPayment{ Rubles{ 50 } },
    };

    std::cout << "\n=== 3.4 std::visit: обработка платежей ===\n";
    for (const Payment& payment : payments) {
        std::visit(Overloaded{
            [](const CashPayment& cash) {
                std::cout << "Наличными: " << cash.amount << "\n";
            },
            [](const CardPayment& card) {
                std::cout << "Картой *" << card.lastDigits
                          << ": " << card.amount << "\n";
            },
            [](const Waiver& waiver) {
                std::cout << "Списан: " << waiver.reason << "\n";
            }
            }, payment);
    }

    std::cout << "\n=== 3.5 Обобщённая лямбда: сумма оплаченных ===\n";
    Rubles paid{};
    for (const Payment& payment : payments) {
        std::visit([&paid](const auto& concrete) {
            if constexpr (requires { concrete.amount; }) {
                paid += concrete.amount;
            }
            }, payment);
    }
    std::cout << "Всего оплачено: " << paid << "\n";

    std::cout << "\n=== 3.6 std::get_if: поиск наличных ===\n";
    for (const Payment& payment : payments) {
        if (const auto* cash = std::get_if<CashPayment>(&payment)) {
            std::cout << "Найдены наличные: " << cash->amount << "\n";
        }
    }

    // ЗАХВАТ ЛЯМБД 

    std::cout << "\n=== 4.1 Захват по значению vs по ссылке ===\n";
    int limit = 10;
    auto byValue = [limit](const Report& r) { return r.daysSince > limit; };
    auto byReference = [&limit](const Report& r) { return r.daysSince > limit; };

    std::cout << "limit = 10: по значению "
        << std::ranges::count_if(reports, byValue)
        << ", по ссылке " << std::ranges::count_if(reports, byReference) << "\n";

    limit = 30;
    std::cout << "limit = 30: по значению "
        << std::ranges::count_if(reports, byValue)
        << " (не изменилось), по ссылке "
        << std::ranges::count_if(reports, byReference) << " (изменилось)\n";

    std::cout << "\n=== 4.2 Захват [this] ===\n";
    ReportRegistry reportRegistry;
    reportRegistry.Add({ "Центральный", "Пожар", 0, true });
    reportRegistry.Add({ "Заводской", "Разлив", 12, false });
    reportRegistry.Add({ "Ленинский", "Наводнение", 40, false });
    reportRegistry.Add({ "Октябрьский", "Обрушение", 2, false });

    std::cout << "Льготные дни 3: должников " << reportRegistry.CountDebtors() << "\n";
    reportRegistry.SetGraceDays(20);
    std::cout << "Льготные дни 20: должников " << reportRegistry.CountDebtors() << "\n";

    //  STD::FUNCTION В ПОЛЕ

    std::cout << "\n=== 5.1 std::function в поле ===\n";
    FineCalculator calculator{ [](int days) -> Rubles {
        return Rubles{ 10 } *days;
    } };
    std::cout << "Обычное (10 руб/день): 12д=" << calculator.FineFor(12)
        << ", 40д=" << calculator.FineFor(40) << "\n";

    calculator.SetPolicy([](int days) -> Rubles {
        Rubles fine = Rubles{ 5 } *days;
        Rubles cap{ 100 };
        return fine < cap ? fine : cap;
        });
    std::cout << "Студенческое (5 руб/день, макс 100): 12д=" << calculator.FineFor(12)
        << ", 40д=" << calculator.FineFor(40) << "\n";

    //ОБОБЩЁННАЯ ЛЯМБДА

    std::cout << "\n=== 6.1 Обобщённая лямбда printAll ===\n";
    auto printAll = [](const auto& container) {
        for (const auto& element : container) {
            std::cout << element << "; ";
        }
        std::cout << "\n";
        };
    std::cout << "vector<Rubles>: ";
    printAll(fines);
    std::cout << "list<string>: ";
    printAll(evacQueue);

    return 0;
}