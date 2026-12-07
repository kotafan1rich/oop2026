#pragma once

#include <optional>

#include "game/statuses/Status.hpp"
#include "game/world/Point.hpp"

struct StatusConfig;

class Robot;
class World;
class Status;

enum class AbilityType {
    Splash,
    RangedAttack,
    Heal,
    Teleport
};

struct AbilityState {
    AbilityType type;
    int cost;
    int range;
    int power = 0;
    std::optional<StatusConfig> appliedStatus;
};

class Ability {
   public:
    virtual ~Ability() = default;

    virtual bool use(Robot& owner, World& world,
                     std::optional<Point> target) = 0;

    virtual int energyCost() const = 0;
    virtual int range() const = 0;
    virtual AbilityType getType() const = 0;
    virtual AbilityState getState() const = 0;

    virtual void upgrade() = 0;
};
