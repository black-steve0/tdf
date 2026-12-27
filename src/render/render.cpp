#include "menus/start.cpp"

#include "game.h"
#include "globals.h"
#include "raylib.h"

#include <algorithm>

namespace {
constexpr float kCameraHeight = 30.0f;
constexpr float kCameraDistance = 16.0f;
constexpr float kCameraSpeed = 20.0f;

Camera3D camera = {
    .position = {0.0f, kCameraHeight, kCameraDistance},
    .target = {0.0f, 0.0f, 0.0f},
    .up = {0.0f, 1.0f, 0.0f},
    .fovy = 45.0f,
    .projection = CAMERA_PERSPECTIVE,
};

float cameraZoom = 1.0f;

void UpdateGameCamera() {
  if (!running)
    return;

  Vector3 pan = {0.0f, 0.0f, 0.0f};

  if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
    pan.z -= 1.0f;
  if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
    pan.z += 1.0f;
  if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
    pan.x -= 1.0f;
  if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
    pan.x += 1.0f;

  const float step = kCameraSpeed * GetFrameTime();
  camera.target.x += pan.x * step;
  camera.target.z += pan.z * step;

  if (const float wheel = GetMouseWheelMove(); wheel != 0.0f)
    cameraZoom = std::clamp(cameraZoom - wheel * 0.1f, 0.5f, 2.0f);

  camera.position.x = camera.target.x;
  camera.position.y = kCameraHeight * cameraZoom;
  camera.position.z = camera.target.z + kCameraDistance * cameraZoom;
}

void render(Game& game) {
  ClearBackground(Color{18, 25, 38, 255});

  UpdateGameCamera();

  BeginMode3D(camera);
  
  game.draw();
  
  EndMode3D();
}
}
