#include "game/save/SaveReader.hpp"

#include <stdexcept>

#include "game/abilities/Heal.hpp"
#include "game/abilities/RangedAttack.hpp"
#include "game/abilities/Splash.hpp"
#include "game/abilities/Teleport.hpp"
#include "game/statuses/AttackBoost.hpp"
#include "game/statuses/Burning.hpp"
#include "game/statuses/ItemPickup.hpp"
#include "game/statuses/Overload.hpp"
#include "game/statuses/Shield.hpp"
#include "game/statuses/Slowdown.hpp"

bool SaveReader::isValidItem(int value) const {
    for (ItemType type : availableItemTypes) {
        if (static_cast<int>(type) == value) {
            return true;
        }
    }

    return false;
}

void SaveReader::addStatusTotals(
    const std::vector<std::unique_ptr<Status>>& statuses,
    std::vector<long long>& totals) const {
    for (const auto& status : statuses) {
        StatusState state = status->getState();
        int index = static_cast<int>(state.type);
        if (state.type == StatusType::Shield) {
            totals[index] += state.value;
        }

        if (state.type == StatusType::Slowdown ||
            state.type == StatusType::Burning ||
            state.type == StatusType::AttackBoost) {
            totals[index] += state.turns;
        }

        if (totals[index] > std::numeric_limits<int>::max()) {
            throw std::runtime_error(loadStatusErrorText);
        }
    }
}

void SaveReader::validateStatusTotals(const Robot& robot) const {
    std::vector<long long> totals(static_cast<int>(StatusType::AttackBoost) + 1,
                                  0);
    addStatusTotals(robot.getAllStatuses(), totals);
    addStatusTotals(robot.getPendingStatuses(), totals);
}

StatusConfig SaveReader::readStatusConfig(const nlohmann::json& data) const {
    int type = readInt(data, saveTypeField, 0,
                       static_cast<int>(StatusType::ItemPickup));
    StatusConfig config;
    config.stausType = static_cast<StatusType>(type);
    config.turns = readInt(data, saveTurnsField, 0, maximumSavedNumber);
    config.value = readInt(data, saveValueField, 0, maximumSavedNumber);
    StatusState state{config.stausType, config.turns, config.value, false};
    if (!isValidStatus(state) ||
        ((state.type == StatusType::Burning ||
          state.type == StatusType::Slowdown) &&
         state.turns == 0) ||
        (state.type == StatusType::Shield && state.value == 0)) {
        throw std::runtime_error(loadStatusErrorText);
    }

    return config;
}

StatusState SaveReader::readStatusState(const nlohmann::json& data) const {
    int type = readInt(data, saveTypeField, 0,
                       static_cast<int>(StatusType::AttackBoost));
    StatusState state;
    state.type = static_cast<StatusType>(type);
    state.turns = readInt(data, saveTurnsField, 0, maximumSavedNumber);
    state.value = readInt(data, saveValueField, 0, maximumSavedNumber);
    state.consumed = readBool(data, saveConsumedField);
    if (!isValidStatus(state)) {
        throw std::runtime_error(loadStatusErrorText);
    }

    return state;
}

bool SaveReader::isValidStatus(const StatusState& state) const {
    if (state.consumed && state.type != StatusType::Overload &&
        state.type != StatusType::ItemPickup) {
        return false;
    }

    switch (state.type) {
        case StatusType::Slowdown:
            return state.value == 0;
        case StatusType::Overload:
            return state.turns == 0 && state.value == 0;
        case StatusType::Burning:
        case StatusType::AttackBoost:
            return state.value > 0;
        case StatusType::Shield:
            return state.turns == 0;
        case StatusType::ItemPickup:
            return state.turns == 0 && isValidItem(state.value);
    }

    return false;
}

std::unique_ptr<Status> SaveReader::makeStatus(const StatusState& state) const {
    switch (state.type) {
        case StatusType::Slowdown:
            return std::make_unique<Slowdown>(state);
        case StatusType::Overload:
            return std::make_unique<Overload>(state);
        case StatusType::Burning:
            return std::make_unique<Burning>(state);
        case StatusType::Shield:
            return std::make_unique<Shield>(state);
        case StatusType::ItemPickup:
            return std::make_unique<ItemPickup>(state);
        case StatusType::AttackBoost:
            return std::make_unique<AttackBoost>(state);
    }

    throw std::runtime_error(loadStatusErrorText);
}

void SaveReader::readStatuses(const nlohmann::json& data, Robot& robot,
                              const std::string& field, bool pending) const {
    const nlohmann::json& statuses =
        readArray(data, field, maximumSavedEffects);
    for (const nlohmann::json& item : statuses) {
        StatusState state = readStatusState(item);
        if (!pending && robot.getStatus(state.type)) {
            throw std::runtime_error(loadStatusErrorText);
        }

        if (pending) {
            robot.addPendingStatus(makeStatus(state));
        } else {
            robot.addStatus(makeStatus(state));
        }
    }
}

AbilityState SaveReader::readAbilityState(const nlohmann::json& data) const {
    int type = readInt(data, saveTypeField, 0,
                       static_cast<int>(AbilityType::Teleport));
    AbilityState state;
    state.type = static_cast<AbilityType>(type);
    state.cost = readInt(data, saveCostField, 1, maximumSavedNumber);
    state.range = readInt(data, saveRangeField, 0, maximumSavedRadius);
    state.power = readInt(data, savePowerField, 0, maximumSavedNumber);
    const nlohmann::json& applied = data.at(saveAppliedStatusField);
    if (!applied.is_null()) {
        state.appliedStatus = readStatusConfig(applied);
    }

    if (!isValidAbility(state)) {
        throw std::runtime_error(loadAbilityErrorText);
    }

    return state;
}

bool SaveReader::isValidAbility(const AbilityState& state) const {
    switch (state.type) {
        case AbilityType::Heal:
            return state.cost == healCostDeafault && state.range == 0 &&
                   state.power >= healCountDeafault &&
                   (state.power - healCountDeafault) % healUpgradeAmount == 0 &&
                   !state.appliedStatus;
        case AbilityType::RangedAttack:
            return state.cost == rangedAttackCostDeafault &&
                   state.range == rangedAttackRadiusDefault &&
                   state.power >= rangedDamageDefault &&
                   (state.power - rangedDamageDefault) % rangedDamageUpgrade ==
                       0 &&
                   state.appliedStatus &&
                   state.appliedStatus->stausType == StatusType::Burning;
        case AbilityType::Splash:
            return state.cost == splashCostDefault &&
                   state.range >= splashRangeDefault && state.power == 0 &&
                   state.appliedStatus &&
                   state.appliedStatus->stausType == StatusType::Overload;
        case AbilityType::Teleport:
            return state.cost >= teleportMinimumCost &&
                   state.cost <= teleportCostDefault &&
                   state.range == teleportRangeDefault && state.power == 0 &&
                   !state.appliedStatus;
    }

    return false;
}

std::unique_ptr<Ability> SaveReader::makeAbility(
    const AbilityState& state) const {
    switch (state.type) {
        case AbilityType::Heal:
            return std::make_unique<Heal>(state);
        case AbilityType::RangedAttack:
            return std::make_unique<RangedAttack>(state);
        case AbilityType::Splash:
            return std::make_unique<Splash>(state);
        case AbilityType::Teleport:
            return std::make_unique<Teleport>(state);
    }

    throw std::runtime_error(loadAbilityErrorText);
}

void SaveReader::readAbilities(const nlohmann::json& data, Robot& robot) const {
    int maximum = static_cast<int>(AbilityType::Teleport) + 1;
    const nlohmann::json& abilities =
        readArray(data, saveAbilitiesField, maximum);
    for (const nlohmann::json& item : abilities) {
        AbilityState state = readAbilityState(item);
        if (robot.getAbility(state.type)) {
            throw std::runtime_error(loadAbilityErrorText);
        }

        robot.addAbility(makeAbility(state));
    }
}
