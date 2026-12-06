#pragma once

#include "Status.hpp"

class Overload final : public Status {
   private:
    bool consumed_ = false;

   public:
    Overload() = default;
    explicit Overload(const StatusState& state);
    StatusType getType() const override;
    StatusState getState() const override;
    bool isExpire() const override;
    void repeat(const Status& status) override;
    bool blockAbilityAttempt() override;
};
