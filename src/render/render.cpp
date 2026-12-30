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
constexpr float kMaxPitch = 1.55f;
constexpr float kThirdPersonFov = 45.0f;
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
float orbitYaw = 0.0f;
float orbitPitch = atan2f(kCameraHeight, kCameraDistance);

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

  const bool firstPersonLook = firstPerson && running;
  const bool orbitLook =
      !firstPerson && running && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);
  const bool captureMouse = firstPersonLook || orbitLook;
  if (captureMouse && !IsCursorHidden())
    DisableCursor();
  else if (!captureMouse && IsCursorHidden())
    EnableCursor();

  if (firstPersonLook) {
    const Vector2 delta = GetMouseDelta();
    yaw += delta.x * kMouseSensitivity;
    pitch = std::clamp(pitch - delta.y * kMouseSensitivity, -kMaxPitch,
                       kMaxPitch);
    player.setDirection({std::sin(yaw), 0.0f, -std::cos(yaw)});
  } else if (orbitLook) {
    const Vector2 delta = GetMouseDelta();
    orbitYaw -= delta.x * kMouseSensitivity;
    orbitPitch += delta.y * kMouseSensitivity;
  }

const Vector3 target = player.getWorldPosition();
  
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
    const float eyeHeight = playerSize.y * 0.25f + kEyeOffset;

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

  const float radius =
      std::sqrt(kCameraHeight * kCameraHeight + kCameraDistance * kCameraDistance) *
      cameraZoom;
  const float horizontal = radius * std::cos(orbitPitch);
  const float vertical = radius * std::sin(orbitPitch);

  camera.target = {target.x, target.y, target.z};
  camera.position = {target.x + std::sin(orbitYaw) * horizontal,
                     target.y + vertical,
                     target.z + std::cos(orbitYaw) * horizontal};
  camera.fovy = kThirdPersonFov;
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

Ray GetInteractionRay(const Vector2& mousePosition) {
  if (firstPerson) {
    Vector3 direction = {camera.target.x - camera.position.x,
                         camera.target.y - camera.position.y,
                         camera.target.z - camera.position.z};
    const float length = std::sqrt(direction.x * direction.x +
                                   direction.y * direction.y +
                                   direction.z * direction.z);
    if (length > 0.0001f)
      direction = {direction.x / length, direction.y / length,
                   direction.z / length};
    return {camera.position, direction};
  }

  return GetScreenToWorldRay(mousePosition, camera);
}

void renderGame(Game& game, Rml::Context* context, bool allowInteraction) {
  ClearBackground(Color{18, 25, 38, 255});

  const Vector2 mousePosition = GetMousePosition();
  UpdateGameCamera(game);

  const bool hoveringUi = context->GetHoverElement() != nullptr;
  if (running && allowInteraction && !hoveringUi) {
    const Ray ray = GetInteractionRay(mousePosition);
    if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
      game.GetMap().destroyBlock(ray);
    if (IsMouseButtonPressed(MOUSE_BUTTON_RIGHT))
      game.GetMap().placeGlass(ray);
  }

  BeginMode3D(camera);

  game.draw();

  EndMode3D();
}
}

void render(Rml::Context* context) {
	if (IsWindowResized()) {
		Window::windowWidth = GetScreenWidth();
		Window::windowHeight = GetScreenHeight();

		Window::fullscreen = IsWindowFullscreen();
		Window::resized = false;

		context->SetDimensions({Window::windowWidth, Window::windowHeight});
		render_interface->SetViewport(Window::windowWidth, Window::windowHeight);

		rlViewport(0, 0, Window::windowWidth, Window::windowHeight);
	}

	if (Window::resized) {
	  	const int width = GetScreenWidth();
		const int height = GetScreenHeight();
		
	    context->SetDimensions({width, height});
	    render_interface->SetViewport(width, height);
		
	    rlViewport(0, 0, width, height);
		
	    Window::resized = false;
	}

	if (Window::refreshRateChanged) {
		SetTargetFPS(Window::refreshRate);
		Window::refreshRateChanged = false;
	}
	
	rlDrawRenderBatchActive();

	render_interface->BeginFrame();
	context->Render();
	render_interface->EndFrame();

	rlImGuiBegin();
	// ImGui::ShowDemoWindow();
	rlImGuiEnd();

	EndDrawing();
}