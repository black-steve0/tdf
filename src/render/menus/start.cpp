#include <iostream>
#include "raylib.h"
#include "menu.h"
#include "globals.h"

namespace StartMenu {
    namespace {
        Menu menu;

        void Play(const std::string&)
        {
            std::cout << "Starting game\n";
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

    void Show()
    {
        menu.Show();
    }

    void Shutdown()
    {
        // UI::Shutdown() handles unloading.
    }
}
