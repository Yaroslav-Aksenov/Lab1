#pragma once

#include <vector>
#include <memory>
#include <string_view>
#include "Infrastructure.hpp"

namespace emergency {

    // Перегрузка 1: поиск по названию
    inline Infrastructure* Find(std::vector<std::unique_ptr<Infrastructure>>& items, std::string_view name) {
        for (auto& item : items) {
            if (item->GetTitle() == name) {
                return item.get();
            }
        }
        return nullptr;
    }

    // Перегрузка 2: поиск по инвентарному номеру
    inline Infrastructure* Find(std::vector<std::unique_ptr<Infrastructure>>& items, int inventoryNumber) {
        for (auto& item : items) {
            if (item->GetInventoryNumber() == inventoryNumber) {
                return item.get();
            }
        }
        return nullptr;
    }

} // namespace emergency