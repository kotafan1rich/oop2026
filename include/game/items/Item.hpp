#pragma once

#include <array>
#include <memory>

enum ItemType : int {
    Health,
    Energy,
    Attack
};

inline constexpr std::array availableItemTypes{
    ItemType::Health, ItemType::Energy, ItemType::Attack};

class Player;

class Item {
   public:
    virtual ~Item() = default;
    virtual ItemType getType() const = 0;
    virtual bool use(Player& player) = 0;
};

std::unique_ptr<Item> createItem(ItemType type);
