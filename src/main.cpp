#include "globals.h"
#include "rlImGui.h"
#include <imgui.h>
#include <raylib.h>
#include <rlgl.h>

#include <RmlUi/Core.h>
#include <RmlUi_Renderer_GL3.h>

#include <string>

#include "render/render.cpp"
#include "render/input.h"
#include "game.h"

int main() {
  InitWindow(1280, 720, "tdf");
  SetTargetFPS(60);

  Game game;

  rlImGuiSetup(true);

  Rml::String renderer_message;

  if (!RmlGL3::Initialize(&renderer_message))
    return 1;

  Rml::SystemInterface system_interface;
  RenderInterface_GL3 render_interface;

  render_interface.SetViewport(GetScreenWidth(), GetScreenHeight());

  Rml::SetSystemInterface(&system_interface);
  Rml::SetRenderInterface(&render_interface);

  Rml::Initialise();

  const std::string base = GetApplicationDirectory();

  Rml::LoadFontFace(base + "LatoLatin-Regular.ttf");

  Rml::Context *context =
      Rml::CreateContext("main", {GetScreenWidth(), GetScreenHeight()});

  if (!context)
    return 1;

  // Initialize menus
  UI::Initialize(context, base);

  UI::ShowMenu(MenuId::Start);

  while (!WindowShouldClose() && !quitRequested) {
    int mods = 0;

    if (IsKeyDown(KEY_LEFT_SHIFT) || IsKeyDown(KEY_RIGHT_SHIFT))
      mods |= Rml::Input::KM_SHIFT;
    if (IsKeyDown(KEY_LEFT_CONTROL) || IsKeyDown(KEY_RIGHT_CONTROL))
      mods |= Rml::Input::KM_CTRL;
    if (IsKeyDown(KEY_LEFT_ALT) || IsKeyDown(KEY_RIGHT_ALT))
      mods |= Rml::Input::KM_ALT;

    const Vector2 mouse = GetMousePosition();

    context->ProcessMouseMove((int)mouse.x, (int)mouse.y, mods);

    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      context->ProcessMouseButtonDown(0, mods);
    if (IsMouseButtonReleased(MOUSE_BUTTON_LEFT))
      context->ProcessMouseButtonUp(0, mods);
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
      context->ProcessMouseButtonDown(1, mods);
    if (IsMouseButtonReleased(MOUSE_BUTTON_RIGHT))
      context->ProcessMouseButtonUp(1, mods);
    if (const float wheel = GetMouseWheelMove(); wheel != 0.0f)
      context->ProcessMouseWheel(-wheel, mods);

    UIInput::ProcessKeyboard(context, mods);

    context->Update();

    BeginDrawing();
    
    if (inGame) {
    	render(game);
    } else {
    	ClearBackground(RAYWHITE);
    }

    rlDrawRenderBatchActive();

    render_interface.BeginFrame();
    context->Render();
    render_interface.EndFrame();


    rlImGuiBegin();
    // ImGui::ShowDemoWindow();
    rlImGuiEnd();

    EndDrawing();
  }

  // Unload menus before destroying RmlUi
  UI::Shutdown();

  Rml::RemoveContext("main");
  Rml::Shutdown();

  RmlGL3::Shutdown();

  rlImGuiShutdown();
  CloseWindow();

  return 0;
}
