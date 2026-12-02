#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <clocale>


#include "BaseEmergencyType.hpp"
#include "Earthquake.hpp"
#include "Flood.hpp"
#include "Region.hpp"
#include "RiskFactor.hpp"

int main()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    std::cout << "1. Создание объектов\n";

    // регион
    auto moscow = std::make_unique<emergency::Region>("Москва", "77", 12000000);

    // массив unique_ptr<BaseEmergencyType> из разных наследников
    std::vector<std::unique_ptr<emergency::BaseEmergencyType>> emergencies;
    emergencies.push_back(std::make_unique<emergency::Earthquake>("Землетрясение в Камчатке", "Природное", 5, 7.2));
    emergencies.push_back(std::make_unique<emergency::Flood>("Наводнение в Сочи", "Природное", 4, 3.5));

    std::cout << "\n2. Работа через указатель на базовый класс\n";
    for (const auto& item : emergencies)
    {
        std::cout << item->Describe() << "\n";
        std::cout << "Радиус эвакуации: " << item->GetEvacuationRadius() << " км\n";
    }

    std::cout << "\n3. Обработка строк\n";
    const auto& quake = emergencies[0];
    std::cout << "Название: " << quake->GetTitle() << "\n";
    std::cout << "Содержит 'Камчатка': " << (quake->HasKeyword("Камчатка") ? "да" : "нет") << "\n";
    std::cout << "Содержит 'пожар': "<< (quake->HasKeyword("пожар") ? "да" : "нет") << "\n";
    std::cout << "Короткое название: " << quake->GetShortTitle() << "\n";

    std::cout << "\n4. Передача this \n";
    // Объект ЧС сам регистрируется в регионе, передавая *this
    emergencies[0]->RegisterIn(*moscow);

    std::cout << "\n5. Поверхностная копия через shared_ptr\n";
    auto sharedQuake = std::make_shared<emergency::Earthquake>("Общее землетрясение", "Природное", 4, 5.0);

    std::cout << "Счётчик ссылок: " << sharedQuake.use_count() << "\n";  // 1

    {
        // Регион берёт shared_ptr — счётчик растёт
        moscow->SetEmergencyType(sharedQuake);
        std::cout << "После привязки к региону: " << sharedQuake.use_count() << "\n";  // 2

        auto copy = sharedQuake;  // ещё одна копия
        std::cout << "После копирования: " << sharedQuake.use_count() << "\n";  // 3
    } // copy уничтожен — счётчик уменьшается
    std::cout << "После выхода из блока: " << sharedQuake.use_count() << "\n";  // 2

    std::cout << "\n6. Глубокая копия через Clone()\n";
    std::unique_ptr<emergency::BaseEmergencyType> clone = emergencies[0]->Clone();
    std::cout << "Оригинал: " << emergencies[0]->Describe() << "\n";
    std::cout << "Клон:     " << clone->Describe() << "\n";
    std::cout << "Инв. номер оригинала: " << emergencies[0]->GetInventoryNumber() << "\n";
    std::cout << "Инв. номер клона:     " << clone->GetInventoryNumber() << "\n";

    std::cout << "\n7. Оператор присваивания и this\n";
    emergency::Earthquake eq1("Первое", "Природное", 3, 4.0);
    emergency::Earthquake eq2("Второе", "Природное", 2, 3.0);
    eq2 = eq1;  // вызывается operator= с проверкой this == &other
    eq1 = eq1;  // самоприсваивание — не должно ломать объект

    std::cout << "\n8. Уничтожение через указатель на базу\n";
    {
        std::unique_ptr<emergency::BaseEmergencyType> temp =
            std::make_unique<emergency::Earthquake>("Временное", "Природное", 3, 5.5);
        std::cout << "Создано внутри блока\n";
    } // вызывается виртуальный деструктор: сначала ~Earthquake, потом ~BaseEmergencyType

    std::cout << "\n9. Статические инвентарные номера\n";
    emergency::Earthquake eq3("Третье", "Природное", 2, 2.0);
    emergency::Flood fl1("Новое наводнение", "Природное", 3, 1.5);
    std::cout << "Инв. номер eq3: " << eq3.GetInventoryNumber() << "\n";
    std::cout << "Инв. номер fl1: " << fl1.GetInventoryNumber() << "\n";

    return 0;
}