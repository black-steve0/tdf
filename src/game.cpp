#include "game.h"
#include "resources/save.h"
#include <raylib.h>
#include <utility>


Game::Game() : wave(0), ticks(0) {
	
}

Game& GetGame() {
	static Game instance;
	return instance;
}

Game& game = GetGame();

bool Game::createGame(std::string p_name, std::string seed) {
	if (saves::exists(p_name))
		return false;

	Game fresh;
	fresh.name = std::move(p_name);
	return fresh.saveGame(fresh.name);
}

bool Game::saveGame(const std::string& filename) {
	return saves::save(filename, *this);
}

bool Game::loadGame(const std::string& filename) {
	Game loaded;
	if (!saves::load(filename, loaded))
		return false;
	loaded.activeSave = filename;
	*this = std::move(loaded);
	return true;
}

void Game::quitGame() {
	saveGame(activeSave.empty() ? name : activeSave);
}

void Game::handleInput() {
	const bool sprinting = IsKeyDown(KEY_LEFT_SHIFT) && IsKeyDown(KEY_W);
	const float m = sprinting ? 1.6f : 1.0f;
	
	if (IsKeyDown(KEY_W)) player.MoveForward(m, map);
	if (IsKeyDown(KEY_S)) player.MoveBackward(1.0f, map);
	if (IsKeyDown(KEY_A)) player.MoveLeft(m, map);
	if (IsKeyDown(KEY_D)) player.MoveRight(m, map);
	
	if (IsKeyDown(KEY_SPACE)) player.Jump();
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
