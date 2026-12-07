#include "Overload.hpp"

StatusType Overload::getType() const {
    return StatusType::Overload;
}

bool Overload::isExpire() const {
    return consumed_;
}

void Overload::repeat(const Status&) {
}

bool Overload::blockAbilityAttempt() {
    if (consumed_) {
        return false;
    }

    consumed_ = true;
    return true;
}

StatusState Overload::getState() const {
    return {getType(), 0, 0, consumed_};
}

Overload::Overload(const StatusState& state) : consumed_(state.consumed) {
}
