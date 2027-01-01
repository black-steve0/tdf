#pragma once

#include "game/world/map.h"
#include "game/entities/projectiles/projectile.h"
#include "game/entities/friendies/player.h"
#include <cmath>
#include <vector>
#include <RmlUi/Core/Context.h>

struct CameraState {
	static constexpr float OrbitHeight = 30.0f;
	static constexpr float OrbitDistance = 16.0f;

	bool firstPerson = false;
	float pitch = 0.0f;
	float orbitYaw = 0.0f;
	float orbitPitch = std::atan2(OrbitHeight, OrbitDistance);
	float zoom = 1.0f;

	template <class Archive>
	void serialize(Archive& ar) {
		saves::archiveMutableFields(ar, *this);
	}
};

struct Game {
protected:
	Player player;
	Map map;
	std::vector<Entity> entities;
	std::vector<Projectile> projectiles;

	std::string name;
	std::string activeSave;

	int wave;
	int ticks;
	CameraState cameraState;

public:
	bool saveGame(const std::string& filename = "savegame.sav");
	bool loadGame(const std::string& filename = "savegame.sav");
	bool createGame(std::string name = "New Game", std::string seed = "-1");
	void quitGame();
	void update();
	Game();

	void handleInput();
	
	void draw();

	Map& GetMap() { return map; }
	Player& GetPlayer() { return player; }
	const Player& GetPlayer() const { return player; }

	CameraState& GetCameraState() { return cameraState; }

	template <class Archive>
	void serialize(Archive& ar) {
		if (saves::hasCameraState(ar))
			saves::archiveMutableFields<TDF_SAVE_FIELD(Game, activeSave)>(ar, *this);
		else
			saves::archiveMutableFields<TDF_SAVE_FIELD(Game, activeSave), TDF_SAVE_FIELD(Game, cameraState)>(ar, *this);
	}
};

Game& GetGame();
extern Game& game;
