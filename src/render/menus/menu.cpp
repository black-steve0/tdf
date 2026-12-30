
#include "menu.h"
#include "globals.h"

#include <unordered_map>
#include <RmlUi/Core/Elements/ElementFormControlInput.h>

namespace {
  std::unordered_map<MenuId, Menu*> menus;
  std::unordered_map<MenuId, MenuId> returnTargets;
  MenuId currentMenu = MenuId::Start;
  std::vector<std::function<void(const std::string&)>>& initializers() {
    static std::vector<std::function<void(const std::string&)>> value;
    return value;
  }

  const char* EventFor(Rml::Element* element) {
    const Rml::String& tag = element->GetTagName();
    if (tag == "select")
      return "change";

    if (tag == "input") {
      const auto type = element->GetAttribute("type", Rml::String("text"));
      if (type != "button" && type != "submit")
        return "change";
    }
    return "click";
  }
}

bool Menu::Load(Rml::Context *context) {
  auto* loaded = context->LoadDocument(path);
  if (!loaded)
    return false;

  Unload();
  document = loaded;
  for (const auto &registration : registrations)
    Attach(registration.selector, registration.callback);

  return true;
}

void Menu::SetClass(const std::string& id, const std::string& className, bool active) {
    if (!document) return;

    if (Rml::Element* element = document->GetElementById(id)) {
        element->SetClass(className, active);
    }
}

void Menu::AddClass(const std::string& id, const std::string& className) {
    if (!document) return;

    if (Rml::Element* element = document->GetElementById(id)) {
        element->SetClass(className, true);
    }
}

void Menu::RemoveClass(const std::string& id, const std::string& className) {
    if (!document) return;

    if (Rml::Element* element = document->GetElementById(id)) {
        element->SetClass(className, false);
    }
}

void Menu::RemoveClassFromAll(const std::string& targetClass, const std::string& classToRemove)
{
    if (!document) return;

    Rml::ElementList elements;
    document->GetElementsByClassName(elements, targetClass);

    for (Rml::Element* element : elements) {
        element->SetClass(classToRemove, false);
    }
}

void Menu::Show() {
  if (!document)
    return;

  if (hasBeenShown && !document->IsVisible())
    Load(document->GetContext());

  hasBeenShown = true;
  if (showCallback)
    showCallback();
  document->Show();
}

void Menu::SetShowCallback(std::function<void()> callback) {
  showCallback = std::move(callback);
}

void Menu::Hide() {
  if (document)
    document->Hide();
}

void Menu::Unload() {
  if (document) {
    document->Close();
    document = nullptr;
  }
  callbacks.clear();
  hasBeenShown = false;
}

void Menu::RegisterCallback(const std::string &selector, Callback callback) {
  registrations.push_back({selector, callback});

  if (document)
    Attach(selector, callback);
}

void Menu::SetBackCallback(Callback callback) {
  backCallback = std::move(callback);
}

void Menu::TriggerBack() {
  if (backCallback)
    backCallback("");
}

void Menu::Attach(const std::string &selector, const Callback &callback) {
  auto bind = [&](Rml::Element *element) {
    element->AddEventListener(EventFor(element), this);
    callbacks[element] = callback;
  };

  if (auto *element = document->GetElementById(selector)) {
    bind(element);
    return;
  }

  Rml::ElementList elements;
  document->QuerySelectorAll(elements, selector);
  if (elements.empty())
    document->QuerySelectorAll(elements, "." + selector);

  for (auto *element : elements)
    bind(element);
}

void Menu::ProcessEvent(Rml::Event &event) {
  // the element we attached to, even if a child of it was clicked
  auto *element = event.GetCurrentElement();
  auto it = callbacks.find(element);

  if (it == callbacks.end() || !it->second)
    return;

  if (event.GetType() == "change")
    it->second(event.GetParameter("value", Rml::String()));
  else
    it->second(element->GetAttribute("value", Rml::String()));
}


void UI::AddMenu(MenuId id, Menu *menu) { menus[id] = menu; }

bool UI::LoadGame(const std::string& filename) {
  if (!game.loadGame(filename))
    return false;

  inGame = true;
  running = true;
  ShowMenu(MenuId::InGame);
  return true;
}

void UI::RegisterInitializer(std::function<void(const std::string&)> initializer) {
  initializers().push_back(std::move(initializer));
}

void UI::ShowMenu(MenuId id, MenuId returnTo) {
  returnTargets[id] = returnTo;
  currentMenu = id;

  for (auto &[otherId, menu] : menus) {
    if (otherId != id)
      menu->Hide();
  }

  if (auto it = menus.find(id); it != menus.end())
    it->second->Show();
}

void UI::PressBack() {
  if (auto it = menus.find(currentMenu); it != menus.end())
    it->second->TriggerBack();
}

void UI::HideMenu(MenuId id) {
  if (auto it = menus.find(id); it != menus.end())
    it->second->Hide();
}

void UI::Back(MenuId from) {
  MenuId target = MenuId::Start;
  if (auto it = returnTargets.find(from); it != returnTargets.end())
    target = it->second;

  ShowMenu(target);
}

void UI::Initialize(Rml::Context *context, const std::string& base) {
  for (const auto& initializer : initializers())
    initializer(base);

  for (auto &[id, menu] : menus)
    menu->Load(context);
}

void UI::Shutdown() {
  for (auto &[id, menu] : menus)
    menu->Unload();
}

std::string Menu::GetValue(const std::string& id) const {
    auto* element = GetElement(id);
    if (!element) return {};

    if (auto* input = rmlui_dynamic_cast<Rml::ElementFormControlInput*>(element))
        return input->GetValue();

    return element->GetAttribute("value", Rml::String());
}

Rml::Element* Menu::GetElement(const std::string& id) const {
    return document ? document->GetElementById(id) : nullptr;
}
