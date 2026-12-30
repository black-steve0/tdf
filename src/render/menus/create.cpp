#include <cstdio>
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

        void SetNameWarning(bool visible) {
            menu.SetClass("name-required-warning", "visible", visible);
            menu.SetClass("save-name", "invalid", visible);
        }

        void NameChanged(const std::string& name) {
            menu.SetClass("create-error", "visible", false);
            if (!name.empty())
                SetNameWarning(false);
        }

        void Create(const std::string&) {
            const std::string name = menu.GetValue("save-name");
            SetNameWarning(name.empty());
            menu.SetClass("create-error", "visible", false);
            if (name.empty())
                return;

            if (!game.createGame(name) || !UI::LoadGame(name))
                menu.SetClass("create-error", "visible", true);
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/create.rml";

        menu.RegisterCallback("btn-back", Back);
        menu.RegisterCallback("btn-start", Create);
        menu.RegisterCallback("save-name", NameChanged);
        menu.SetBackCallback(Back);

        UI::AddMenu(MenuId::Create, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
