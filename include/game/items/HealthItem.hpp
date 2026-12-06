#pragma once

#include "Item.hpp"

constexpr int healthItemRecovery = 30;

class HealthItem final : public Item {
   public:
    ItemType getType() const override;
    bool use(Player& player) override;
};
