#pragma once

#include <RmlUi/Core.h>

#include <functional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include "game.h"

enum class MenuId {
    Start,
    Settings,
    Select,
    Create,
    InGame,
};

class Menu : public Rml::EventListener {
protected:
    Game& game;
    
public:
    using Callback = std::function<void(const std::string& value)>;

    std::string path;

    Menu() : game(GetGame()) {}

    bool Load(Rml::Context* context);
    void Unload();
    void Show();
    void Hide();
    void SetShowCallback(std::function<void()> callback);

    void SetClass(const std::string& id, const std::string& className, bool active);
    void AddClass(const std::string& id, const std::string& className);
    void RemoveClass(const std::string& id, const std::string& className);
    void RemoveClassFromAll(const std::string& targetClass, const std::string& classToRemove);

    void RegisterCallback(const std::string& selector, Callback callback);
    void SetBackCallback(Callback callback);
    void TriggerBack();
    void ProcessEvent(Rml::Event& event) override;

    std::string GetValue(const std::string& id) const;
    Rml::Element* GetElement(const std::string& id) const;

private:
    struct Registration {
        std::string selector;
        Callback callback;
    };

    void Attach(const std::string& selector, const Callback& callback);

    Rml::ElementDocument* document = nullptr;
    bool hasBeenShown = false;
    std::vector<Registration> registrations;
    std::unordered_map<Rml::Element*, Callback> callbacks;
    Callback backCallback;
    std::function<void()> showCallback;
};

namespace UI {
    bool LoadGame(const std::string& filename);
    void AddMenu(MenuId id, Menu* menu);
    void ShowMenu(MenuId id, MenuId returnTo = MenuId::Start);
    void HideMenu(MenuId id);
    void Back(MenuId from);
    void PressBack();
    void RegisterInitializer(std::function<void(const std::string& base)> initializer);
    void Initialize(Rml::Context* context, const std::string& base);
    void Shutdown();
}
