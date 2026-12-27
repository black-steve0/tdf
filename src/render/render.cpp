#include "menus/start.cpp"

#include "game.h"
#include "globals.h"
#include "raylib.h"
#include "render/models/model.h"

#include "rlImGui.h"
#include <imgui.h>
#include <RmlUi_Renderer_GL3.h>
#include <RmlUi/Core.h>
#include <rlgl.h>

#include <algorithm>
#include <cmath>
#include <memory>

namespace {
constexpr float kCameraHeight = 30.0f;
constexpr float kCameraDistance = 16.0f;
constexpr float kEyeOffset = 0.1f;
constexpr float kFrontOffset = 0.1f;
constexpr float kFirstPersonLookDistance = 10.0f;
constexpr float kMouseSensitivity = 0.003f;
constexpr float kMaxPitch = 1.4f;
std::unique_ptr<RenderInterface_GL3> render_interface;
std::unique_ptr<Rml::SystemInterface> system_interface;

Camera3D camera = {
    .position = {0.0f, kCameraHeight, kCameraDistance},
    .target = {0.0f, 0.0f, 0.0f},
    .up = {0.0f, 1.0f, 0.0f},
    .fovy = 45.0f,
    .projection = CAMERA_PERSPECTIVE,
};

float cameraZoom = 1.0f;
bool firstPerson = false;
float yaw = 0.0f;
float pitch = 0.0f;

void UpdateGameCamera(Game& game) {
  auto& player = game.GetPlayer();
  const auto& playerPosition = player.getPosition();
  const auto& playerSize = player.getSize();

  if (IsKeyPressed(KEY_F5)) {
    firstPerson = !firstPerson;
    if (firstPerson) {
      const auto dir = player.getDirection();
      yaw = std::atan2(dir.x, -dir.z);
      pitch = 0.0f;
    }
  }

  const bool mouseLook = firstPerson && running;
  if (mouseLook && !IsCursorHidden())
    DisableCursor();
  else if (!mouseLook && IsCursorHidden())
    EnableCursor();

  if (mouseLook) {
    const Vector2 delta = GetMouseDelta();
    yaw += delta.x * kMouseSensitivity;
    pitch = std::clamp(pitch - delta.y * kMouseSensitivity, -kMaxPitch,
                       kMaxPitch);
    player.setDirection({std::sin(yaw), 0.0f, -std::cos(yaw)});
  }

  const Rml::Vector3<float> target = {playerPosition.x, playerPosition.y, playerPosition.z};

  if (firstPerson) {
    const Rml::Vector3<float> rawDirection = player.getDirection();
    float dx = rawDirection.x;
    float dz = rawDirection.z;
    const float length = std::sqrt(dx * dx + dz * dz);
    if (length > 0.0001f) {
      dx /= length;
      dz /= length;
    } else {
      dx = 0.0f;
      dz = -1.0f;
    }

    // Put the eye in front of the player's cube so we don't see it from inside.
    const float frontDistance = playerSize.x * 0.5f + kFrontOffset;
    const float eyeHeight = playerSize.y * 0.5f + kEyeOffset;

    camera.position = {target.x + dx * frontDistance,
                       target.y + eyeHeight,
                       target.z + dz * frontDistance};

    const float cosPitch = std::cos(pitch);
    camera.target = {camera.position.x + dx * cosPitch * kFirstPersonLookDistance,
                     camera.position.y + std::sin(pitch) * kFirstPersonLookDistance,
                     camera.position.z + dz * cosPitch * kFirstPersonLookDistance};
    camera.fovy = 90.0f;
    return;
  }

  if (running) {
    if (const float wheel = GetMouseWheelMove(); wheel != 0.0f)
      cameraZoom = std::clamp(cameraZoom - wheel * 0.1f, 0.5f, 2.0f);
  }

  camera.target = {target.x, target.y, target.z};
  camera.position.x = target.x;
  camera.position.y = target.y + kCameraHeight * cameraZoom;
  camera.position.z = target.z + kCameraDistance * cameraZoom;
}

int renderInit() {
  Models::Load();
  

  rlImGuiSetup(true);
 
	Rml::String renderer_message;
 
	if (!RmlGL3::Initialize(&renderer_message))
		return 1;
 
	system_interface = std::make_unique<Rml::SystemInterface>();
	render_interface = std::make_unique<RenderInterface_GL3>();
 
	render_interface->SetViewport(GetScreenWidth(), GetScreenHeight());
 
	Rml::SetSystemInterface(system_interface.get());
	Rml::SetRenderInterface(render_interface.get());
 
	Rml::Initialise();
	return 0;
}

void renderEnd() {
  Models::Unload();
  
  UI::Shutdown();
 
	Rml::RemoveContext("main");
	Rml::Shutdown();
 
	render_interface.reset();
	system_interface.reset();
 
	RmlGL3::Shutdown();
 
	rlImGuiShutdown();
	CloseWindow();
}

void renderGame(Game& game) {
  ClearBackground(Color{18, 25, 38, 255});

  UpdateGameCamera(game);

  BeginMode3D(camera);
  
  game.draw();
  
  EndMode3D();
}
}

void render(Rml::Context* context) {
  

	rlDrawRenderBatchActive();

	render_interface->BeginFrame();
	context->Render();
	render_interface->EndFrame();

	rlImGuiBegin();
	// ImGui::ShowDemoWindow();
	rlImGuiEnd();

	EndDrawing();
}