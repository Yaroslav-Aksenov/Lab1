#include <cstdlib>
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <clocale>
#include <windows.h>  


#include "BaseEmergencyType.hpp"
#include "Earthquake.hpp"
#include "Flood.hpp"
#include "Region.hpp"
#include "RiskFactor.hpp"

#include "Infrastructure.hpp"
#include "StandardDamageStrategy.hpp"
#include "CriticalDamageStrategy.hpp"
#include "IDamageable.hpp"
#include "DamageException.hpp"

using namespace emergency;

// работает через интерфейс IDamageable- не знает конкретных классов
void ApplyDamageToAll(std::vector<IDamageable*>& objects, double baseDamage) {
    for (auto* obj : objects) {
        if (obj->CanBeDamaged()) {
            obj->ApplyDamage(baseDamage);
            std::cout << "Применён урон " << baseDamage << ". Текущий урон: "
                << obj->DamageLvl() << "\n";
        }
        else {
            std::cout << "Объект уже уничтожен\n";
        }
    }
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    try {
        // раннее и позднее связывания

        std::cout << "=== Раннее и позднее связывание ===\n";

        auto bridge = std::make_unique<Infrastructure>(
            "Мост", "Транспорт", 3, 100,
            std::make_unique<StandardDamageStrategy>());

        BaseEmergencyType* basePtr = bridge.get();

        std::cout << "Describe (позднее связывание): " << basePtr->Describe() << "\n";
        std::cout << "Category (раннее связывание): " << basePtr->GetCategory() << "\n";

        

        // dynamic_cast 
        std::cout << "\n=== Проверка типа (dynamic_cast) ===\n";

        IDamageable* damageable = dynamic_cast<IDamageable*>(basePtr);
        if (damageable != nullptr) {
            std::cout << "Объект реализует IDamageable\n";
        }
        else {
            std::cout << "Объект не реализует IDamageable\n";
        }

        //работа через интерфейс 
        std::cout << "\n=== Работа через интерфейс IDamageable ===\n";

        auto school = std::make_unique<Infrastructure>(
            "Школа", "Социальная", 2, 80,
            std::make_unique<StandardDamageStrategy>());

        std::vector<IDamageable*> damageableObjects = { bridge.get(), school.get() };
        ApplyDamageToAll(damageableObjects, 30);

        // статическое конфигурирование 
        std::cout << "\n=== Статическое конфигурирование ===\n";

        auto hospital = std::make_unique<Infrastructure>(
            "Больница", "Медицина", 4, 120,
            std::make_unique<CriticalDamageStrategy>(2.0));  // Урон умножается на 2

        std::cout << "Больница создана с критической стратегией (x2)\n";
        hospital->ApplyDamage(25);
        std::cout << "Урон после ApplyDamage(25): " << hospital->DamageLvl() << "\n";

        //динамическое конфигурирование 
        std::cout << "\n=== Динамическое конфигурирование ===\n";

        std::cout << "Меняем стратегию моста на критическую (x1.5)\n";
        bridge->SetDamageStrategy(std::make_unique<CriticalDamageStrategy>(1.5));
        bridge->ApplyDamage(20);
        std::cout << "Урон моста после смены стратегии: " << bridge->DamageLvl() << "\n";

        // исключения 
        std::cout << "\n=== Исключения ===\n";

        // Уничтоженире моста
        std::cout << "Уничтожаем мост...\n";
        while (!bridge->IsDestroyed()) {
            bridge->ApplyDamage(50);
        }
        std::cout << "Мост уничтожен. Урон: " << bridge->DamageLvl() << "\n";

        // попытка повредить уничтоженный объект
        std::cout << "\nПопытка повредить уничтоженный мост:\n";
        try {
            bridge->ApplyDamage(10);
        }
        catch (const DamageException& e) {
            std::cout << "Перехвачено исключение: " << e.what() << "\n";
        }

        // попытка починить неповреждённый объект
        std::cout << "\nПытаемся починить неповреждённую школу:\n";
        try {
            school->Repair();
        }
        catch (const DamageException& e) {
            std::cout << "Перехвачено исключение: " << e.what() << "\n";
        }

        // Успешная починка
        std::cout << "\nПовреждаем школу и чиним:\n";
        school->ApplyDamage(40);
        std::cout << "Урон школы: " << school->DamageLvl() << "\n";
        school->Repair();
        std::cout << "Урон школы после ремонта: " << school->DamageLvl() << "\n";

    }
    catch (const std::exception& e) {
        std::cerr << "Неожиданная ошибка: " << e.what() << "\n";
    }

    return 0;
}
