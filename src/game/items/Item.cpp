#include "game/items/Item.hpp"

#include "game/items/AttackItem.hpp"
#include "game/items/EnergyItem.hpp"
#include "game/items/HealthItem.hpp"

std::unique_ptr<Item> createItem(ItemType type) {
    switch (type) {
        case ItemType::Health:
            return std::make_unique<HealthItem>();
        case ItemType::Energy:
            return std::make_unique<EnergyItem>();
        case ItemType::Attack:
            return std::make_unique<AttackItem>();
    }

    return nullptr;
}
