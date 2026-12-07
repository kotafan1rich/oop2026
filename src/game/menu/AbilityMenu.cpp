#include "game/menu/AbilityMenu.hpp"

AbilityMenu::AbilityMenu(Terminal& terminal, Input& input)
    : terminal_(terminal), input_(input) {
}

std::string AbilityMenu::getAbilityText(AbilityType type) const {
    switch (type) {
        case AbilityType::Heal:
            return healText;
        case AbilityType::RangedAttack:
            return rangedAttackText;
        case AbilityType::Splash:
            return splashText;
        case AbilityType::Teleport:
            return teleportText;
    }

    return {};
}

std::string AbilityMenu::buildMenu(std::vector<AbilityType> abilities) {
    std::string result = abilityMenuTitleText;
    int number = 1;
    for (AbilityType ability : abilities) {
        result +=
            std::to_string(number) + ": " + getAbilityText(ability) + "\n";
        number++;
    }

    return result + abilityMenuBackText;
}

std::optional<AbilityType> AbilityMenu::choose() {
    return choose({AbilityType::Splash, AbilityType::RangedAttack,
                   AbilityType::Heal, AbilityType::Teleport});
}

std::optional<AbilityType> AbilityMenu::choose(
    std::vector<AbilityType> available) {
    if (available.empty()) {
        return std::nullopt;
    }

    while (true) {
        terminal_.draw(buildMenu(available));
        int index = -1;
        switch (input_.getChoice()) {
            case Choice::Quit:
                return std::nullopt;
            case Choice::One:
                index = 0;
                break;
            case Choice::Two:
                index = 1;
                break;
            case Choice::Three:
                index = 2;
                break;
            case Choice::Four:
                index = 3;
                break;
            default:
                break;
        }

        if (index >= 0 && index < static_cast<int>(available.size())) {
            return available[index];
        }
    }
}
