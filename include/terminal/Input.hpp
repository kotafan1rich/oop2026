#pragma once

#include <string>
#include <vector>

#include "terminal/Terminal.hpp"

constexpr int controlsBindingsPerLine = 3;
const std::string spaceKeyName = "SPACE";
const std::string enterKeyName = "ENTER";
const std::string tabKeyName = "TAB";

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
    bool readBinding(const std::string& line,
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
