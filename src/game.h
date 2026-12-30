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

	std::string name;

	int wave;
	int ticks;

public:
	bool saveGame(const std::string& filename = "savegame.sav");
	bool loadGame(const std::string& filename = "savegame.sav");
	void createGame(std::string name = "New Game", std::string seed = "-1");
	void startGame(std::string name);
	void quitGame();
	void update();
	Game();

	void handleInput();
	
	void draw();

	Map& GetMap() { return map; }
	Player& GetPlayer() { return player; }
	const Player& GetPlayer() const { return player; }

	template <class Archive>
	void serialize(Archive& ar) {
		ar(player, map, entities, projectiles, name, wave, ticks);
	}
};

Game& GetGame();
extern Game& game;
