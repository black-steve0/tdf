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
constexpr float kCameraHeight = CameraState::OrbitHeight;
constexpr float kCameraDistance = CameraState::OrbitDistance;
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

bool UpdateCursorCapture(bool firstPerson) {
	const bool captureMouse = inGame && running &&
		(firstPerson || IsMouseButtonDown(MOUSE_BUTTON_RIGHT));
	if (captureMouse == IsCursorHidden())
		return false;
	if (captureMouse)
		DisableCursor();
	else
		EnableCursor();
	return true;
}

void UpdateGameCamera(Game& game, bool acceptLookInput) {
	auto& player = game.GetPlayer();
	auto& view = game.GetCameraState();
	const auto playerSize = player.getSize();

	const bool firstPersonLook = view.firstPerson && running;
	const bool orbitLook =
		!view.firstPerson && running && IsMouseButtonDown(MOUSE_BUTTON_RIGHT);

	if (acceptLookInput && firstPersonLook) {
		const Vector2 delta = GetMouseDelta();
		const auto dir = player.getDirection();
		const float yaw = std::atan2(dir.x, -dir.z) + delta.x * kMouseSensitivity;
		view.pitch = std::clamp(view.pitch - delta.y * kMouseSensitivity, -kMaxPitch,
		 kMaxPitch);
		player.setDirection({std::sin(yaw), 0.0f, -std::cos(yaw)});
	} else if (acceptLookInput && orbitLook) {
		const Vector2 delta = GetMouseDelta();
		view.orbitYaw -= delta.x * kMouseSensitivity;
		view.orbitPitch += delta.y * kMouseSensitivity;
	}

	const Vector3 target = player.getWorldPosition();

	if (view.firstPerson) {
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

		const float cosPitch = std::cos(view.pitch);
		camera.target = {camera.position.x + dx * cosPitch * kFirstPersonLookDistance,
		 camera.position.y + std::sin(view.pitch) * kFirstPersonLookDistance,
		 camera.position.z + dz * cosPitch * kFirstPersonLookDistance};
		camera.fovy = 90.0f;
		return;
	}

	if (running) {
		if (const float wheel = GetMouseWheelMove(); wheel != 0.0f)
			view.zoom = std::clamp(view.zoom - wheel * 0.1f, 0.5f, 2.0f);
	}

	const float radius =
		std::sqrt(kCameraHeight * kCameraHeight + kCameraDistance * kCameraDistance) *
		view.zoom;
	const float horizontal = radius * std::cos(view.orbitPitch);
	const float vertical = radius * std::sin(view.orbitPitch);

	camera.target = {target.x, target.y, target.z};
	camera.position = {target.x + std::sin(view.orbitYaw) * horizontal,
	 target.y + vertical,
	 target.z + std::cos(view.orbitYaw) * horizontal};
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

Ray GetInteractionRay(const Vector2& mousePosition, bool firstPerson) {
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

void renderGame(Game& game, Rml::Context* context, Vector2 mousePosition,
                bool allowInteraction, bool acceptLookInput) {
	ClearBackground(Color{18, 25, 38, 255});

	UpdateGameCamera(game, acceptLookInput);

	const bool firstPerson = game.GetCameraState().firstPerson;
	if (running && allowInteraction && (firstPerson || !context->GetHoverElement())) {
		const Ray ray = GetInteractionRay(mousePosition, firstPerson);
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
