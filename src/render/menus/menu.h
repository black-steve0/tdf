#pragma once

#include <RmlUi/Core.h>

#include <functional>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

enum class MenuId {
    Start,
    Settings,
    Select,
    Create,
};

class Menu : public Rml::EventListener {
public:
    using Callback = std::function<void(const std::string& value)>;

    std::string path;

    bool Load(Rml::Context* context);
    void Unload();
    void Show();
    void Hide();

    void SetClass(const std::string& id, const std::string& className, bool active);
    void RemoveClass(const std::string& id, const std::string& className);
    void RemoveClassFromAll(const std::string& targetClass, const std::string& classToRemove);

    void RegisterCallback(const std::string& selector, Callback callback);
    void ProcessEvent(Rml::Event& event) override;

private:
    struct Registration {
        std::string selector;
        Callback callback;
    };

    void Attach(const std::string& selector, const Callback& callback);

    Rml::ElementDocument* document = nullptr;
    std::vector<Registration> registrations;
    std::unordered_map<Rml::Element*, Callback> callbacks;
};

namespace UI {
    void AddMenu(MenuId id, Menu* menu);
    void ShowMenu(MenuId id);
    void HideMenu(MenuId id);
    void RegisterInitializer(std::function<void(const std::string& base)> initializer);
    void Initialize(Rml::Context* context, const std::string& base);
    void Shutdown();
}

namespace StartMenu {
    void Initialize(const std::string& base);
    void Show();
    void Shutdown();
}

namespace SettingsMenu {
    void Initialize(const std::string& base);
    void Show();
    void Shutdown();
}

namespace SelectionMenu {
    void Initialize(const std::string& base);
}
