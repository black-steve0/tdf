#include "game.h"
#include <raylib.h>


Game::Game() {
	
}

void Game::createGame() {
	player = Player();

	map.newMap();

	
	
}

void Game::handleInput() {
	const bool sprinting = IsKeyDown(KEY_LEFT_SHIFT) && IsKeyDown(KEY_W);
	const float m = sprinting ? 1.6f : 1.0f;
	
	if (IsKeyDown(KEY_W)) player.MoveForward(m, map);
	if (IsKeyDown(KEY_S)) player.MoveBackward(1.0f, map);
	if (IsKeyDown(KEY_A)) player.MoveLeft(m, map);
	if (IsKeyDown(KEY_D)) player.MoveRight(m, map);
	
	if (IsKeyDown(KEY_SPACE)) player.Jump();
	if (IsKeyReleased(KEY_SPACE)) player.StopJump();
}

void Game::update() {
	player.update(GetFrameTime(), map);
	// for (auto& entity : entities) {
	// 	entity.update();
	// }
	// for (auto& projectile : projectiles) {
	// 	projectile.update();
	// }
}

void Game::draw() {
	map.draw();
	player.draw();
	// for (auto& entity : entities) {
	// 	entity.draw();
	// }
	// for (auto& projectile : projectiles) {
	// 	projectile.draw();
	// }
}