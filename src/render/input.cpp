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

    void ProcessMouse(Rml::Context* context, int modifiers, bool captured) {
        static bool wasCaptured = false;
        if (captured) {
            if (!wasCaptured) {
                context->ProcessMouseLeave();
                context->ProcessMouseButtonUp(0, modifiers);
            }
            wasCaptured = true;
            return;
        }
        wasCaptured = false;

        const Vector2 mouse = GetMousePosition();
        context->ProcessMouseMove(static_cast<int>(mouse.x), static_cast<int>(mouse.y), modifiers);
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            context->ProcessMouseButtonDown(0, modifiers);
        if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
            context->ProcessMouseButtonUp(0, modifiers);
        if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
            context->ProcessMouseButtonDown(1, modifiers);
        if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
            context->ProcessMouseButtonUp(1, modifiers);
        if (const float wheel = GetMouseWheelMove(); wheel != 0.0f)
            context->ProcessMouseWheel(-wheel, modifiers);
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
