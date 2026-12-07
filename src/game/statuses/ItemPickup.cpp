#include "game/statuses/ItemPickup.hpp"

#include "game/units/Player.hpp"

ItemPickup::ItemPickup(ItemType item) : item_(item) {
}

StatusType ItemPickup::getType() const {
    return StatusType::ItemPickup;
}

bool ItemPickup::isExpire() const {
    return collected_;
}

void ItemPickup::repeat(const Status&) {
}

void ItemPickup::apply(Player& player) {
    if (!collected_) {
        player.addItem(item_);
        collected_ = true;
    }
}

StatusState ItemPickup::getState() const {
    return {getType(), 0, static_cast<int>(item_), collected_};
}

ItemPickup::ItemPickup(const StatusState& state)
    : item_(static_cast<ItemType>(state.value)), collected_(state.consumed) {
}
