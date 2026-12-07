#include "game/units/Player.hpp"

#include <algorithm>

Player::Player() : Robot(defaultPlayerSpeed) {
    setTeam(Team::Friend);
    setHealCount(defaultPlayerHeal);
}

Player::~Player() {
}

void Player::setExperience(int experience) {
    if (experience >= 0) {
        experience_ = experience;
    }
}

int Player::getExperience() const {
    return experience_;
}

void Player::setVisibiltyRadius(int radius) {
    if (radius > 0) {
        visibiltyRadius_ = radius;
    }
}

int Player::getVisibiltyRadius() const {
    return visibiltyRadius_;
}

bool Player::isInRadius(const Point& target) const {
    return getPosition().dist(target) <= getVisibiltyRadius();
}

int Player::gainExp(int value) {
    if (value <= 0) {
        return 0;
    }

    experience_ += value;
    int levelBefore = getLevel();
    while (experience_ >= expToNextLevel()) {
        experience_ -= expToNextLevel();
        setLevel(getLevel() + 1);

        setMaxHealth(getMaxHealth() + healthPerLevel);
        setAttack(getBaseAttack() + attackPerLevel);
        setMaxEnergy(getMaxEnergy() + energyPerLevel);
    }

    return getLevel() - levelBefore;
}

int Player::expToNextLevel() const {
    return getLevel() * experiencePerLevel;
}

void Player::prepareForLevel() {
    clearStatuses();
    setEnergy(getMaxEnergy());
}

void Player::addItem(ItemType type) {
    auto item = createItem(type);
    if (item) {
        items_.push_back(std::move(item));
    }
}

int Player::getItemCount(ItemType type) const {
    return std::count_if(
        items_.begin(), items_.end(),
        [type](const auto& item) { return item->getType() == type; });
}

bool Player::useItem(ItemType type) {
    auto item = std::find_if(
        items_.begin(), items_.end(),
        [type](const auto& item) { return item->getType() == type; });
    if (item == items_.end() || !(*item)->use(*this)) {
        return false;
    }

    items_.erase(item);
    return true;
}

InteractResult Player::interact(Robot& other) {
    if (other.getTeam() == Team::Friend) {
        heal(other.getHealCount());
        return InteractResult::HealSelf;
    }

    return Robot::interact(other);
}

void Player::onTurnEnd() {
    Robot::onTurnEnd();
}
