#pragma once

#include <vector>

struct Map {
public:
	static constexpr int Width = 25;
	static constexpr int Depth = 25;
	static constexpr int Layers = 1;
	static constexpr float TileSize = 4.0f;

	Map();

	int GetTile(int x, int z, int y = 0) const;
	void SetTile(int x, int z, int value, int y = 0);

private:
	// [x][z][y]
	std::vector<std::vector<std::vector<int>>> map;
};
