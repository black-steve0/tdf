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

        void ResolutionChanged(const std::string& value) {
            if (value == "1920x1080") {
                Window::ChangeResolution(1920, 1080);
            } else if (value == "1280x720") {
                Window::ChangeResolution(1280, 720);
            } else if (value == "854x480") {
            	Window::ChangeResolution(854, 480);
            }
        }

        void DisplayModeChanged(const std::string& value) {
            if (value == "windowed" && Window::fullscreen) {
            	Window::Fullscreen(false);
            } else if (value == "fullscreen" && !Window::fullscreen) {
            	Window::Fullscreen(true);
            }
        }

        void RefreshRateChanged(const std::string& value) {
            Window::refreshRate = std::stoi(value);
            Window::ChangeRefreshRate(Window::refreshRate);
        }

        void VsyncChanged(const std::string& value) {
            Window::ToggleVsync(value == "on");
        }

    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/setting.rml";

        menu.RegisterCallback("open", Open);
        menu.RegisterCallback("back", Back);
        menu.RegisterCallback("resolution", ResolutionChanged);
        menu.RegisterCallback("display-mode", DisplayModeChanged);
        menu.RegisterCallback("fps-limit", RefreshRateChanged);
        menu.RegisterCallback("vsync", VsyncChanged);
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
