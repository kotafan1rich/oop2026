#include "terminal/Input.hpp"

#include <fstream>
#include <sstream>

char Input::parseKey(const std::string& name) const {
    if (name == spaceKeyName) return ' ';
    if (name == enterKeyName) return '\n';
    if (name == tabKeyName) return '\t';
    if (name.size() == 1 && name[0] >= '!' && name[0] <= '~') {
        return name[0];
    }
    return '\0';
}

std::string Input::keyName(char key) const {
    if (key == ' ') return spaceKeyName;
    if (key == '\n') return enterKeyName;
    if (key == '\t') return tabKeyName;
    return std::string(1, key);
}

Input::Input(Terminal& terminal) : terminal_(terminal) {
    setDefaultBindings();
}

Input::~Input() {}

void Input::setDefaultBindings() {
    bindings_ = {
        {"Up", Command::Up, 'w'},
        {"Down", Command::Down, 's'},
        {"Right", Command::Right, 'd'},
        {"Left", Command::Left, 'a'},
        {"Wait", Command::Wait, 'r'},
        {"Quit", Command::Quit, 'q'},
        {"Use", Command::Use, 'e'},
        {"Enter", Command::Enter, '\n'},
        {"NextBacklightingMode", Command::NextBacklightingMode, '\t'},
        {"UseHealthItem", Command::UseHealthItem, '1'},
        {"UseEnergyItem", Command::UseEnergyItem, '2'},
        {"UseAttackItem", Command::UseAttackItem, '3'},
    };
}

bool Input::loadBindings(const std::string& path) {
    setDefaultBindings();
    std::ifstream file(path);
    if (!file.is_open()) return false;

    std::vector<KeyBinding> loadedBindings;
    std::string line;
    while (std::getline(file, line)) {
        if (!readBinding(line, loadedBindings)) return false;
    }

    if (file.bad() || loadedBindings.size() != bindings_.size()) return false;

    bindings_ = loadedBindings;
    return true;
}

bool Input::readBinding(const std::string& line,
                         std::vector<KeyBinding>& loadedBindings) const {
    std::istringstream row(line);
    std::string commandName;
    if (!(row >> commandName)) return true;
    if (commandName[0] == '#') return true;

    std::string keyText;
    std::string extra;
    if (!(row >> keyText)) return false;
    if (row >> extra) return false;

    char key = parseKey(keyText);
    if (key == '\0') return false;
    return addBinding(commandName, key, loadedBindings);
}

bool Input::addBinding(const std::string& commandName, char key,
                        std::vector<KeyBinding>& loadedBindings) const {
    for (const KeyBinding& binding : bindings_) {
        if (binding.name != commandName) continue;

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
    int count = 0;
    std::string hint = "Controls:\n";
    for (const KeyBinding& binding : bindings_) {
        hint += "  " + binding.name + "=" + keyName(binding.key);
        count++;
        if (count % controlsBindingsPerLine == 0) hint += "\n";
    }
    if (count % controlsBindingsPerLine != 0) hint += "\n";
    return hint;
}

Command Input::getCommand() const {
    return getCommand(terminal_.readChar());
}

Command Input::getCommand(char key) const {
    if (key == '\0') return Command::Quit;
    for (const KeyBinding& binding : bindings_) {
        if (binding.key == key) return binding.command;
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
            return Choice::Quit;
        default:
            return Choice::None;
    }
}
