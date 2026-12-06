#pragma once

#include "Status.hpp"

constexpr int defaultBurningDamage = 5;

class Burning final : public Status {
   private:
    int remainingTurns_;
    int damage_;

   public:
    explicit Burning(const StatusState& state);
    explicit Burning(int turns, int damage = defaultBurningDamage);
    StatusType getType() const override;
    StatusState getState() const override;
    bool isExpire() const override;
    void repeat(const Status& status) override;
    void onTurnEnd(Robot& owner) override;
};
