#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <windows.h>

#include "Rubles.hpp"
#include "Search.hpp"
#include "Utils.hpp"
#include "Catalog.hpp"

#include "BaseEmergencyType.hpp"
#include "Infrastructure.hpp"
#include "StandardDamageStrategy.hpp"

using namespace emergency;

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::vector<std::unique_ptr<Infrastructure>> items;
    items.push_back(std::make_unique<Infrastructure>("Мост", "Транспорт", 1, 100, std::make_unique<StandardDamageStrategy>()));
    items.push_back(std::make_unique<Infrastructure>("Школа", "Социальная", 2, 80, std::make_unique<StandardDamageStrategy>()));

    try {
        // === Тест operator<< для иерархии ===
        std::cout << "=== Тест operator<< для иерархии ===\n";
        for (const auto& item : items) {
            std::cout << *item << "\n";
        }

        const BaseEmergencyType& baseRef = *items[0];
        std::cout << "Через ссылку на базу: " << baseRef << "\n";

        // === Тест класса Rubles ===
        std::cout << "\n=== Тест класса Rubles ===\n";
        Rubles fine{ 10 };
        Rubles deposit{ 250, 50 };
        Rubles total = fine * 12 + deposit;
        total += Rubles{ 0, 99 };
        std::cout << "Итого: " << total << "\n";
        std::cout << "fine < deposit: " << std::boolalpha << (fine < deposit) << "\n";
        std::cout << "fine == 10 руб.: " << (fine == Rubles{ 10, 0 }) << "\n";

        // === Тест перегрузки функций Find ===
        std::cout << "\n=== Тест перегрузки функций Find ===\n";
        auto* foundByName = Find(items, "Мост");
        auto* foundByNumber = Find(items, items[1]->GetInventoryNumber());

        std::cout << "Найдено по названию: " << (foundByName ? foundByName->GetTitle() : "не найдено") << "\n";
        std::cout << "Найдено по номеру: " << (foundByNumber ? foundByNumber->GetTitle() : "не найдено") << "\n";

        // === Тест шаблонной функции Percent ===
        std::cout << "\n=== Тест шаблонной функции Percent ===\n";

        int destroyed = 2;
        int totalCount = 10;
        std::cout << "Процент уничтоженных (int): " << Percent(destroyed, totalCount) << "%\n";

        double damage = 45.5;
        double maxDurability = 100.0;
        std::cout << "Процент повреждений (double): " << Percent(damage, maxDurability) << "%\n";

        // === Тест шаблонного класса Catalog ===
        std::cout << "\n=== Тест шаблонного класса Catalog ===\n";

        Catalog<Infrastructure> infraCatalog{ "Инфраструктура" };
        infraCatalog.Add(std::make_unique<Infrastructure>("Мост", "Транспорт", 1, 100, std::make_unique<StandardDamageStrategy>()));
        infraCatalog.Add(std::make_unique<Infrastructure>("Школа", "Социальная", 2, 80, std::make_unique<StandardDamageStrategy>()));

        std::cout << "Каталог: " << infraCatalog.GetName() << "\n";
        std::cout << "Всего объектов: " << infraCatalog.Size() << "\n";

        infraCatalog[0].ApplyDamage(100);
        std::cout << "Уничтожено: " << infraCatalog.CountDestroyed() << "\n";

        for (std::size_t i = 0; i < infraCatalog.Size(); ++i) {
            std::cout << infraCatalog[i] << "\n";
        }

        Catalog<Infrastructure> backupCatalog{ "Резерв" };
        backupCatalog.Add(std::make_unique<Infrastructure>("Больница", "Медицина", 3, 120, std::make_unique<StandardDamageStrategy>()));

        std::cout << "\nДо TakeAll:\n";
        std::cout << "infraCatalog: " << infraCatalog.Size() << " объектов\n";
        std::cout << "backupCatalog: " << backupCatalog.Size() << " объектов\n";

        infraCatalog.TakeAll(backupCatalog);

        std::cout << "\nПосле TakeAll:\n";
        std::cout << "infraCatalog: " << infraCatalog.Size() << " объектов\n";
        std::cout << "backupCatalog: " << backupCatalog.Size() << " объектов\n";
    }
    catch (const std::exception& e) {
        std::cerr << "Неожиданная ошибка: " << e.what() << "\n";
    }

    return 0;
}