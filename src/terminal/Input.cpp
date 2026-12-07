#include "terminal/Input.hpp"

#include <fstream>

char Input::parseKey(const std::string& name) const {
    if (name == spaceKeyName) {
        return ' ';
    }

    if (name == tabKeyName) {
        return '\t';
    }

    if (name.size() == 1 && name[0] >= '!' && name[0] <= '~') {
        return name[0];
    }

    return '\0';
}

std::string Input::keyName(char key) const {
    if (key == ' ') {
        return spaceKeyName;
    }

    if (key == '\t') {
        return tabKeyName;
    }

    return std::string(1, key);
}

Input::Input(Terminal& terminal) : terminal_(terminal) {
    setDefaultBindings();
}

Input::~Input() {
}

void Input::setDefaultBindings() {
    bindings_ = {
        {"Up", Command::Up, 'w'},
        {"Down", Command::Down, 's'},
        {"Right", Command::Right, 'd'},
        {"Left", Command::Left, 'a'},
        {"Wait", Command::Wait, 'r'},
        {"Quit", Command::Quit, 'q'},
        {"Use", Command::Use, 'e'},
        {"NextBacklightingMode", Command::NextBacklightingMode, '\t'},
        {"UseHealthItem", Command::UseHealthItem, '1'},
        {"UseEnergyItem", Command::UseEnergyItem, '2'},
        {"UseAttackItem", Command::UseAttackItem, '3'},
        {"Save", Command::Save, 'k'},
        {"Load", Command::Load, 'l'},
    };
}

bool Input::loadBindings(const std::string& path) {
    setDefaultBindings();

    std::ifstream file(path);
    if (!file.is_open()) {
        return false;
    }

    try {
        nlohmann::json document = nlohmann::json::parse(file);
        const nlohmann::json& bindings = document.at(bindingsJsonField);
        if (!bindings.is_array() || file.bad()) {
            return false;
        }

        std::vector<KeyBinding> loadedBindings;
        for (const nlohmann::json& binding : bindings) {
            if (!readBinding(binding, loadedBindings)) {
                return false;
            }
        }

        if (loadedBindings.size() != bindings_.size()) {
            return false;
        }

        bindings_ = loadedBindings;
        return true;
    } catch (const nlohmann::json::exception&) {
        return false;
    }
}

bool Input::readBinding(const nlohmann::json& data,
                        std::vector<KeyBinding>& loadedBindings) const {
    if (!data.is_object() || data.size() != 2) {
        return false;
    }

    const nlohmann::json& command = data.at(commandJsonField);
    const nlohmann::json& keyText = data.at(keyJsonField);
    if (!command.is_string() || !keyText.is_string()) {
        return false;
    }

    char key = parseKey(keyText.get<std::string>());
    if (key == '\0') {
        return false;
    }

    return addBinding(command.get<std::string>(), key, loadedBindings);
}

bool Input::addBinding(const std::string& commandName, char key,
                       std::vector<KeyBinding>& loadedBindings) const {
    for (const KeyBinding& binding : bindings_) {
        if (binding.name != commandName) {
            continue;
        }

        for (const KeyBinding& loaded : loadedBindings) {
            if (loaded.command == binding.command || loaded.key == key) {
                return false;
            }
        }

        loadedBindings.push_back({binding.name, binding.command, key});
        return true;
    }

    return false;
}

std::string Input::getControlsHint() const {
    std::string hint = movementHintText + getKeyName(Command::Up) + "/" +
                       getKeyName(Command::Down) + "/" +
                       getKeyName(Command::Left) + "/" +
                       getKeyName(Command::Right);
    hint += waitHintText + getKeyName(Command::Wait);
    hint += abilityHintText + getKeyName(Command::Use);
    hint += modeHintText + getKeyName(Command::NextBacklightingMode) + "\n";
    hint += itemsHintText + getKeyName(Command::UseHealthItem) + "/" +
            getKeyName(Command::UseEnergyItem) + "/" +
            getKeyName(Command::UseAttackItem);
    hint += quitHintText + getKeyName(Command::Quit);
    hint += saveHintText + getKeyName(Command::Save);
    hint += loadHintText + getKeyName(Command::Load) + "\n";
    return hint;
}

std::string Input::getKeyName(Command command) const {
    for (const KeyBinding& binding : bindings_) {
        if (binding.command == command) {
            return keyName(binding.key);
        }
    }

    return {};
}

Command Input::getCommand() const {
    return getCommand(terminal_.readChar());
}

Command Input::getCommand(char key) const {
    if (key == '\0') {
        return Command::Quit;
    }

    if (key == '\n') {
        return Command::Enter;
    }

    for (const KeyBinding& binding : bindings_) {
        if (binding.key == key) {
            return binding.command;
        }
    }

    return Command::None;
}

Choice Input::getChoice() const {
    char c = terminal_.readChar();
    switch (c) {
        case '1':
            return Choice::One;
        case '2':
            return Choice::Two;
        case '3':
            return Choice::Three;
        case '4':
            return Choice::Four;
        case 'q':
        case '\0':
            return Choice::Quit;
        default:
            return Choice::None;
    }
}
