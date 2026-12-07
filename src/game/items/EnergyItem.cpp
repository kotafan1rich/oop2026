#include "game/items/EnergyItem.hpp"

#include "game/units/Player.hpp"

ItemType EnergyItem::getType() const {
    return ItemType::Energy;
}

bool EnergyItem::use(Player& player) {
    if (player.getEnergy() == player.getMaxEnergy()) {
        return false;
    }

    player.restoreEnergy(energyItemRecovery);
    return true;
}
