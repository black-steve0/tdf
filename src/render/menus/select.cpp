#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "menu.h"
#include "globals.h"

namespace SelectionMenu {
    
    namespace {
        Menu menu;

        std::vector<MenuId> currentCategory = {};

        void Back(const std::string&) {
            if (!currentCategory.empty()) {
                currentCategory.pop_back();
            } else {
                currentCategory.clear();
                UI::ShowMenu(MenuId::Start);
            }
        }

        void Create(const std::string& category) {
            UI::ShowMenu(MenuId::Create);
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/select.rml";

        menu.RegisterCallback("btn-create", Create);
        menu.RegisterCallback("btn-back", Back);
        menu.SetBackCallback(Back);

        UI::AddMenu(MenuId::Select, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
