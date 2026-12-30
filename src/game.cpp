#include "game.h"
#include "resources/save.h"
#include <raylib.h>


Game::Game() : wave(0), ticks(0) {
	
}

Game& GetGame() {
	static Game instance;
	return instance;
}

Game& game = GetGame();

void Game::createGame(std::string p_name, std::string seed) {
	player = Player();
	map.newMap();
	wave = 0;
	ticks = 0;
	this->name = p_name;

	saveGame(name);
	// loadGame("savegame.sav");
	// saves::loadQuick("save")
	
}

bool Game::saveGame(const std::string& filename) {
	return saves::save(filename, *this);
}

bool Game::loadGame(const std::string& filename) {
	return saves::load(filename, *this);
}

void Game::startGame(std::string name) {
	loadGame(name);
}

void Game::quitGame() {
	std::printf("name: %s\n", name.c_str());
	saveGame(name);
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