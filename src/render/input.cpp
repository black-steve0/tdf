#include "input.h"

#include "raylib.h"

namespace UIInput {
    namespace {
        Rml::Input::KeyIdentifier ToRmlKey(int key) {
            switch (key) {
            case KEY_BACKSPACE: return Rml::Input::KI_BACK;
            case KEY_TAB: return Rml::Input::KI_TAB;
            case KEY_ENTER: return Rml::Input::KI_RETURN;
            case KEY_ESCAPE: return Rml::Input::KI_ESCAPE;
            case KEY_LEFT: return Rml::Input::KI_LEFT;
            case KEY_RIGHT: return Rml::Input::KI_RIGHT;
            case KEY_UP: return Rml::Input::KI_UP;
            case KEY_DOWN: return Rml::Input::KI_DOWN;
            case KEY_DELETE: return Rml::Input::KI_DELETE;
            case KEY_HOME: return Rml::Input::KI_HOME;
            case KEY_END: return Rml::Input::KI_END;
            default: return Rml::Input::KI_UNKNOWN;
            }
        }
    }

    void ProcessKeyboard(Rml::Context* context, int modifiers) {
        constexpr int keys[] = {
            KEY_BACKSPACE, KEY_TAB, KEY_ENTER, KEY_ESCAPE,
            KEY_LEFT, KEY_RIGHT, KEY_UP, KEY_DOWN, KEY_DELETE,
            KEY_HOME, KEY_END
        };

        for (const int key : keys) {
            const auto rml_key = ToRmlKey(key);
            if (IsKeyPressed(key))
                context->ProcessKeyDown(rml_key, modifiers);
            if (IsKeyReleased(key))
                context->ProcessKeyUp(rml_key, modifiers);
        }

        for (int character = GetCharPressed(); character != 0;
             character = GetCharPressed())
            context->ProcessTextInput(static_cast<Rml::Character>(character));
    }
}
