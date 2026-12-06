#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>

#include "terminal/Terminal.hpp"

const std::string spaceKeyName = "SPACE";
const std::string tabKeyName = "TAB";
const std::string movementHintText = "Move ";
const std::string waitHintText = "  Rest ";
const std::string abilityHintText = "  Ability ";
const std::string modeHintText = "  Mode ";
const std::string itemsHintText = "Items ";
const std::string quitHintText = "  Back ";
const std::string saveHintText = "  Save ";
const std::string loadHintText = "  Load ";
const std::string bindingsJsonField = "bindings";
const std::string commandJsonField = "command";
const std::string keyJsonField = "key";

enum class Command {
    Up,
    Down,
    Right,
    Left,
    Wait,
    Quit,
    Use,
    Enter,
    NextBacklightingMode,
    UseHealthItem,
    UseEnergyItem,
    UseAttackItem,
    Save,
    Load,
    None,
};

enum class Choice {
    One,
    Two,
    Three,
    Four,
    Quit,
    None,
};

class Input {
   private:
    struct KeyBinding {
        std::string name;
        Command command;
        char key;
    };

    Terminal& terminal_;
    std::vector<KeyBinding> bindings_;

    void setDefaultBindings();
    char parseKey(const std::string& name) const;
    std::string keyName(char key) const;
    std::string getKeyName(Command command) const;
    bool readBinding(const nlohmann::json& data,
                     std::vector<KeyBinding>& loadedBindings) const;
    bool addBinding(const std::string& commandName, char key,
                    std::vector<KeyBinding>& loadedBindings) const;

   public:
    explicit Input(Terminal& terminal);
    ~Input();

    bool loadBindings(const std::string& path);
    std::string getControlsHint() const;
    Command getCommand() const;
    Command getCommand(char key) const;
    Choice getChoice() const;
};
