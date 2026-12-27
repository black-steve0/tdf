#pragma once

#include "game/world/map.h"
#include "game/entities/projectiles/projectile.h"
#include "game/entities/friendies/player.h"
#include <vector>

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
	Game();
	void draw();

	Map& GetMap() { return map; }

};
