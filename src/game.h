#pragma once

#include "game/world/map.h"
#include "game/entities/projectiles/projectile.h"
#include "game/entities/friendies/player.h"
#include <vector>
#include <RmlUi/Core/Context.h>

struct Game {
protected:
	Player player;
	Map map;
	std::vector<Entity> entities;
	std::vector<Projectile> projectiles;

	int wave;
	int ticks;

public:
	void createGame();
	void loadGame();
	void update();
	Game();

	void handleInput();
	
	void draw();

	Map& GetMap() { return map; }
	Player& GetPlayer() { return player; }
	const Player& GetPlayer() const { return player; }
};
