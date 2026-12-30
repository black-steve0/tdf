#include "globals.h"
#include <raylib.h>

#include <string>

#include "game.h"
#include "render/input.h"
#include "render/render.cpp"

int main() {
	InitWindow(Window::windowWidth, Window::windowHeight, "tdf");
	SetTargetFPS(Window::refreshRate);
	SetExitKey(KEY_NULL);

	Game& game = GetGame();
	if (renderInit() != 0)
		return 1;

	const std::string base = GetApplicationDirectory();

	Rml::LoadFontFace(base + "LatoLatin-Regular.ttf");

	Rml::Context *context = Rml::CreateContext(
		"main", 
		{GetScreenWidth(), GetScreenHeight()}
		);

	if (!context)
		return 1;

	// Initialize menus
	UI::Initialize(context, base);

	UI::ShowMenu(MenuId::Start);

	while (!WindowShouldClose() && !quitRequested) {
		const bool wasInGame = inGame;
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
		if (IsKeyPressed(KEY_ESCAPE))
			UI::PressBack();
		if (IsKeyPressed(KEY_F11))
			ToggleFullscreen();
		context->Update();

		BeginDrawing();

		if (inGame) {
			if (running) {
				game.handleInput();
				game.update();
			}
			renderGame(game, context, wasInGame);
			DrawCircleV({(float)Window::windowWidth/2, (float)Window::windowHeight/2}, 2, RAYWHITE);
		} else {
			ClearBackground(RAYWHITE);
		}
		
		render(context);
	}

	renderEnd();

	// Unload menus before destroying RmlUi

	return 0;
}
