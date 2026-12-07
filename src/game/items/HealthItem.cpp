#include "game/items/HealthItem.hpp"

#include "game/units/Player.hpp"

ItemType HealthItem::getType() const {
    return ItemType::Health;
}

bool HealthItem::use(Player& player) {
    if (player.getHealth() == player.getMaxHealth()) {
        return false;
    }

    player.heal(healthItemRecovery);
    return true;
}
