#include <iostream>
#include "raylib.h"
#include "menu.h"
#include "globals.h"

namespace StartMenu {
    namespace {
        Menu menu;

        void Play(const std::string&)
        {
            UI::ShowMenu(MenuId::Select);
        }

        void Settings(const std::string&)
        {
            UI::ShowMenu(MenuId::Settings);
        }

        void Quit(const std::string&)
        {
            quitRequested = true;
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/start.rml";

        menu.RegisterCallback("play", Play);
        menu.RegisterCallback("settings", Settings);
        menu.RegisterCallback("quit", Quit);

        UI::AddMenu(MenuId::Start, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }

    void Show()
    {
        menu.Show();
    }
}
