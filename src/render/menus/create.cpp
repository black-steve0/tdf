#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "menu.h"
#include "globals.h"

namespace CreationMenu {
    namespace {
        Menu menu;

        std::vector<MenuId> currentCategory = {};

        void Back(const std::string&) {
            if (!currentCategory.empty()) {
                currentCategory.pop_back();
            } else {
                currentCategory.clear();
                UI::ShowMenu(MenuId::Select);
            }
        }

        void StartGame() {
            UI::ShowMenu(MenuId::InGame);
            inGame = true;
            running = true;
        }

        void Create(const std::string&) {
	        // Temporary skip
            StartGame();
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/create.rml";

        // menu.RegisterCallback("open", Open);
        menu.RegisterCallback("back", Back);
        menu.RegisterCallback("btn-start", Create);

        UI::AddMenu(MenuId::Create, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
