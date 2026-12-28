#include <iostream>
#include <string>
#include <vector>
#include "raylib.h"
#include "menu.h"
#include "globals.h"

namespace SettingsMenu {
    namespace {
        Menu menu;

        std::vector<MenuId> currentCategory = {};

        void Back(const std::string&) {
            if (!currentCategory.empty()) {
                currentCategory.pop_back();
            } else {
                currentCategory.clear();
                UI::Back(MenuId::Settings);
            }
        }

        void SetActive(const std::string& category, bool active) {
            menu.RemoveClassFromAll("selected", "selected");
            menu.RemoveClassFromAll("active", "active");
            menu.SetClass(category + "-button", "selected", active);
            menu.SetClass(category, "active", active);
        }

        void Open(const std::string& category) {
	        SetActive(category, true);
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/setting.rml";

        menu.RegisterCallback("open", Open);
        menu.RegisterCallback("back", Back);
        menu.SetBackCallback(Back);

        UI::AddMenu(MenuId::Settings, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
