#pragma once

#include <string>
#include <vector>
#include <optional>

#include "game/abilities/Ability.hpp"
#include "terminal/Input.hpp"
#include "terminal/Terminal.hpp"

const std::string splashText = "Удар вокруг";
const std::string rangedAttackText = "Дальний удар";
const std::string healText = "Лечение";
const std::string teleportText = "Телепортация";
const std::string abilityMenuTitleText = "Выбери способность:\n";
const std::string abilityMenuBackText = "q. Назад\n";

class AbilityMenu {
   private:
    Terminal& terminal_;
    Input& input_;
    std::string getAbilityText(AbilityType type) const;

   public:
    AbilityMenu(Terminal& terminal, Input& input);

    std::string buildMenu(std::vector<AbilityType> available);

    std::optional<AbilityType> choose();
    std::optional<AbilityType> choose(std::vector<AbilityType> available);
};
