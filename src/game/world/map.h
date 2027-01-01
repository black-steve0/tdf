#pragma once

#include <raylib.h>
#include <vector>
#include "resources/save_fields.h"

struct Map {
public:
	enum Type {
		AIR,
		GRASS,
		GLASS,
		COUNT,
	};

	Map();

	int getTile(int x, int y, int z) const;
	void setTile(int x, int y, int z, int value);
	void newMap(int seed = -1);

	static int getWidth() { return Width; }
	static int getLength() { return Length; }
	static int getHeight() { return Height; }
	static float getTileSize() { return TileSize; }

	bool isSolid(int x, int y, int z) const;
	bool intersectsSolid(float minX, float minY, float minZ,
	                     float maxX, float maxY, float maxZ) const;
	bool destroyBlock(const Ray& ray);
	bool placeGlass(const Ray& ray);

	void draw();

	template <class Archive>
	void serialize(Archive& ar) { saves::archiveMutableFields(ar, *this); }

protected:
	static constexpr int Width = 25;
	static constexpr int Length = 25;
	static constexpr int Height = 10;
	static constexpr float TileSize = 4.0f;
	// [x][y][z]
	int seed = -1;
	std::vector<std::vector<std::vector<int>>> map;

	bool raycast(const Ray& ray, int& hitX, int& hitY, int& hitZ,
	             Vector3& hitNormal) const;
};
