#include "menu.h"
#include "resources/save.h"

namespace SelectionMenu {
    
    namespace {
        Menu menu;

        class SaveSelection : public Rml::EventListener {
            void ProcessEvent(Rml::Event& event) override {
                const auto filename = event.GetCurrentElement()->GetAttribute("value", Rml::String());
                menu.SetClass("load-error", "visible", !UI::LoadGame(filename));
            }
        } saveSelection;

        void Back(const std::string&) {
            UI::ShowMenu(MenuId::Start);
        }

        void Create(const std::string&) {
            UI::ShowMenu(MenuId::Create);
        }

        void PopulateSaves() {
            auto* list = menu.GetElement("save-list");
            if (!list)
                return;

            list->SetInnerRML("");
            menu.SetClass("load-error", "visible", false);
            const auto filenames = saves::list();
            menu.SetClass("saves", "empty", filenames.empty());

            auto* document = list->GetOwnerDocument();
            for (const auto& filename : filenames) {
                auto row = document->CreateElement("div");
                row->SetClass("save", true);
                row->SetAttribute("value", filename);
                const std::string label = filename.substr(0, filename.size() - 4);
                row->AppendChild(document->CreateTextNode(label.empty() ? "Untitled" : label));
                row->AddEventListener("click", &saveSelection);
                list->AppendChild(std::move(row));
            }
        }
    }

    void Initialize(const std::string& base)
    {
        menu.path = base + "assets/menus/rml/select.rml";

        menu.RegisterCallback("btn-create", Create);
        menu.RegisterCallback("btn-back", Back);
        menu.SetBackCallback(Back);
        menu.SetShowCallback(PopulateSaves);

        UI::AddMenu(MenuId::Select, &menu);
    }

    namespace {
        const bool registered = [] {
            UI::RegisterInitializer([](const std::string& base) { Initialize(base); });
            return true;
        }();
    }
}
