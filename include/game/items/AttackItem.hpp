#pragma once

#include "Item.hpp"

constexpr int attackItemDuration = 3;
constexpr int attackItemBonus = 5;

class AttackItem final : public Item {
   public:
    ItemType getType() const override;
    bool use(Player& player) override;
};
