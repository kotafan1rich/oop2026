#include "game/items/AttackItem.hpp"

#include "game/statuses/AttackBoost.hpp"
#include "game/units/Player.hpp"

ItemType AttackItem::getType() const {
    return ItemType::Attack;
}

bool AttackItem::use(Player& player) {
    player.addStatus(
        std::make_unique<AttackBoost>(attackItemDuration, attackItemBonus));
    return true;
}
