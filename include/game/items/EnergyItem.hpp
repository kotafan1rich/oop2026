#pragma once

#include "Item.hpp"

constexpr int energyItemRecovery = 30;

class EnergyItem final : public Item {
   public:
    ItemType getType() const override;
    bool use(Player& player) override;
};
