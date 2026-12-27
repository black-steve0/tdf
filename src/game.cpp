#include "game.h"

Game::Game() {
	
}

void Game::createGame() {
	player = Player();

	map.newMap();

	
	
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