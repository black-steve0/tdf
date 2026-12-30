#include <iostream>
#include <string>
#include <vector>
#include "render/menus/menu.h"
#include "globals.h"


namespace InGameMenu {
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

        void PauseGame() {
        	running = false;
        }

        void Pause(const std::string&) {
            PauseGame();
            menu.AddClass("pause-menu", "open");
        }

        void QuitSave(const std::string&) {
            running = false;
            inGame = false;
            menu.RemoveClass("pause-menu", "open");
            game.quitGame();
            UI::ShowMenu(MenuId::Start);
        }

        void Settings(const std::string&) {
            UI::ShowMenu(MenuId::Settings, MenuId::InGame);
        }

        void Resume(const std::string&) {
            running = true;
            menu.RemoveClass("pause-menu", "open");
        }

        void TogglePause(const std::string&) {
            if (running)
                Pause("");
            else
                Resume("");
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/inGame.rml";

        // menu.RegisterCallback("open", Open);
        menu.RegisterCallback("btn-pause", Pause);

        menu.RegisterCallback("btn-resume", Resume);
        menu.RegisterCallback("btn-settings", Settings);
        menu.RegisterCallback("btn-menu", QuitSave);
        menu.SetBackCallback(TogglePause);
        menu.SetShowCallback([] {
            menu.SetClass("pause-menu", "open", !running);
        });

        UI::AddMenu(MenuId::InGame, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
