#pragma once

#include <vector>

struct Map {
public:

	Map();

	int getTile(int x, int z, int y = 0) const;
	void setTile(int x, int z, int value, int y = 0);
	void newMap(int seed = -1);

	void draw();

protected:
	static constexpr int Width = 25;
	static constexpr int Depth = 25;
	static constexpr int Layers = 1;
	static constexpr float TileSize = 4.0f;
	// [x][z][y]
	int seed;
	std::vector<std::vector<std::vector<int>>> map;
};
