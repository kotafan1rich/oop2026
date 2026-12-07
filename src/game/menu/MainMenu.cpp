#include "game/menu/MainMenu.hpp"

std::string MainMenu::chooseMode() {
    while (true) {
        terminal_.draw(modeMenuText);
        switch (terminal_.readChar()) {
            case '1':
                return presetModeName;
            case '2':
                return randomModeName;
            case '3':
                return endlessModeName;
            case '4':
                return fileModeName;
            case 'q':
                return {};
            case '\0':
                return exitModeName;
        }
    }
}

std::string MainMenu::choose(const std::string& message) {
    while (true) {
        terminal_.draw(message + mainMenuText);
        char key = terminal_.readChar();
        if (key == 'q' || key == '\0') {
            return exitModeName;
        }

        if (key == '2') {
            return loadModeName;
        }

        if (key == '1') {
            std::string mode = chooseMode();
            if (!mode.empty()) {
                return mode;
            }
        }
    }
}
