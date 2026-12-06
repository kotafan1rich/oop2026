#pragma once

#include "Status.hpp"

constexpr int defaultSlowdownDuration = 1;

class Slowdown final : public Status {
   private:
    int remainingTurns_;

   public:
    explicit Slowdown(const StatusState& state);
    explicit Slowdown(int turns = defaultSlowdownDuration);
    StatusType getType() const override;
    StatusState getState() const override;
    bool isExpire() const override;
    void repeat(const Status& status) override;
    bool blocksMovement() const override;
    void onTurnEnd(Robot& owner) override;
};
