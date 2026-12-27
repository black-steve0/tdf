#include "game.h"
#include <raylib.h>


Game::Game() {
	
}

void Game::createGame() {
	player = Player();

	map.newMap();

	
	
}

void Game::handleInput() {
	if (IsKeyDown(KEY_W) || IsKeyDown(KEY_UP))
	    player.MoveForward();
	if (IsKeyDown(KEY_S) || IsKeyDown(KEY_DOWN))
	    player.MoveBackward();
	if (IsKeyDown(KEY_A) || IsKeyDown(KEY_LEFT))
	    player.MoveLeft();
	if (IsKeyDown(KEY_D) || IsKeyDown(KEY_RIGHT))
	    player.MoveRight();
	if (IsKeyDown(KEY_SPACE))
	    player.Jump();
}

void Game::update() {
	player.update();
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