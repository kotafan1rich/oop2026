#pragma once

#include "Ability.hpp"

constexpr int teleportCostDefault = 10;
constexpr int teleportRangeDefault = 5;
constexpr int teleportCostReduction = 1;
constexpr int teleportMinimumCost = 1;

class Teleport final : public Ability {
   private:
    int cost_ = teleportCostDefault;
    int range_ = teleportRangeDefault;

   public:
    Teleport() = default;
    explicit Teleport(const AbilityState& state);
    bool use(Robot& owner, World& world, std::optional<Point> target);
    int range() const;
    int energyCost() const;
    AbilityType getType() const;
    AbilityState getState() const override;
    void upgrade();
};
