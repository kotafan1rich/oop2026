#pragma once

#include <memory>
#include <vector>

#include "Robot.hpp"
#include "game/items/Item.hpp"

constexpr int defaultExpiriense = 0;
constexpr int experiencePerLevel = 100;
constexpr int defaultPlayerSpeed = 2;
constexpr int defaultPlayerHeal = 4;
constexpr int defaultVisibiltyRadius = 5;
constexpr int initialPlayerAttack = 20;
const Point initialPlayerPosition(1, 1);

class Player : public Robot {
   private:
    int experience_ = defaultExpiriense;
    int visibiltyRadius_ = defaultVisibiltyRadius;
    std::vector<std::unique_ptr<Item>> items_;

   public:
    Player();
    ~Player();

    void setExperience(int experience);
    int getExperience() const;
    int gainExp(int value) override;
    int expToNextLevel() const;
    void addItem(ItemType type);
    int getItemCount(ItemType type) const;
    bool useItem(ItemType type);
    void prepareForLevel();

    void setVisibiltyRadius(int radius);
    int getVisibiltyRadius() const;
    bool isInRadius(const Point& target) const;

    InteractResult interact(Robot& other) override;

    void onTurnEnd();
};
