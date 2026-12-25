#include "map.h"

Map::Map()
	: map(Width,
	      std::vector<std::vector<int>>(
	          Depth, std::vector<int>(Layers, 0))) {}

int Map::GetTile(int x, int z, int y) const {
	return map[x][z][y];
}

void Map::SetTile(int x, int z, int value, int y) {
	map[x][z][y] = value;
}
