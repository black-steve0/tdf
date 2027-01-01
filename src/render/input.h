#pragma once

#include <RmlUi/Core.h>

namespace UIInput {
    void ProcessMouse(Rml::Context* context, int modifiers, bool captured);
    void ProcessKeyboard(Rml::Context* context, int modifiers);
}
