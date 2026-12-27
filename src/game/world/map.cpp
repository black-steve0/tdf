#include "map.h"
#include <raylib.h>
#include <random>

Map::Map()
	: map(Width,
	      std::vector<std::vector<int>>(
	          Depth, std::vector<int>(Layers, 0))) {}

int Map::getTile(int x, int z, int y) const {
	return map[x][z][y];
}

void Map::setTile(int x, int z, int value, int y) {
	map[x][z][y] = value;
}

void Map::newMap(int seed) {
	if (seed == -1) {
		seed = std::random_device()();
	}
	std::mt19937 rng(seed);
	
}

Color TileColor(int tile, int x, int z) {
  if (tile == 0) {
    return ((x + z) % 2 == 0) ? Color{86, 145, 86, 255}
                              : Color{78, 134, 78, 255};
  }
  return Color{120, 90, 60, 255};
}

void Map::draw() {
	for (int x = 0; x < Width; x++) {
		for (int z = 0; z < Depth; z++) {
			for (int y = 0; y < Layers; y++) {
				int tile = getTile(x, z, y);
				const float px = (x - Width * 0.5f + 0.5f) * TileSize;
				const float pz = (z - Depth * 0.5f + 0.5f) * TileSize;
				DrawPlane({px, 0.0f, pz}, {TileSize, TileSize}, TileColor(tile, x, z));
			}
		}
	}
}
