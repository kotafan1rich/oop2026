#pragma once

#include <memory>

#include "Ability.hpp"
#include "game/statuses/Status.hpp"
#include "game/statuses/Burning.hpp"

constexpr int rangedAttackCostDeafault = 5;
constexpr int rangedAttackRadiusDefault = 3;
constexpr int rangedDamageDefault = 15;
constexpr int rangedDamageUpgrade = 5;
constexpr int rangedBurningDuration = 3;
constexpr StatusConfig rangedBurningDefault{
    StatusType::Burning, rangedBurningDuration, defaultBurningDamage};

class RangedAttack final : public Ability {
   private:
    int cost_ = rangedAttackCostDeafault;
    int range_ = rangedAttackRadiusDefault;
    int damage_ = rangedDamageDefault;
    StatusConfig appliedStatusConfig_ = rangedBurningDefault;

   public:
    RangedAttack() = default;
    explicit RangedAttack(const AbilityState& state);
    bool use(Robot& owner, World& world, std::optional<Point> target) override;
    int energyCost() const override;
    int range() const override;
    AbilityType getType() const override;
    AbilityState getState() const override;
    void addAppliedStatus(StatusConfig statusConfig);
    std::unique_ptr<Status> createAppliedStatus();
    void upgrade() override;
};
