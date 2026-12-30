#include "map.h"
#include <cmath>
#include <raylib.h>
#include <random>

Map::Map()
	: map(Width,
	      std::vector<std::vector<int>>(
	          Height, std::vector<int>(Length, Type::AIR))) {
	newMap();
}

int Map::getTile(int x, int y, int z) const {
	return map[x][y][z];
}

void Map::setTile(int x, int y, int z, int value) {
	map[x][y][z] = value;
}

void Map::newMap(int seed) {
	// if (seed == -1) {
	// 	seed = std::random_device()();
	// }
	// std::mt19937 rng(seed);

	for (int x = 0; x < Width; x++) {
		for (int z = 0; z < Length; z++) {
			for (int y = 0; y < 3; y++) {
				map[x][y][z] = Type::GRASS;
			}
		}
	}
}

Color TileColor(int tile, int x, int z) {
  if (tile == Map::GRASS) {
    return ((x + z) % 2 == 0) ? Color{86, 145, 86, 255}
                              : Color{78, 134, 78, 255};
  }
  if (tile == Map::GLASS) {
    return Color{170, 225, 255, 170};
  }
  return Color{120, 90, 60, 255};
}

void Map::draw() {
	for (int x = 0; x < Width; x++) {
		for (int y = 0; y < Height; y++) {
			for (int z = 0; z < Length; z++) {
				const int tile = getTile(x, y, z);
				if (tile == Type::AIR) {
					continue;
				}
				const Vector3 center = {(float)x, (float)y, (float)z};
				DrawCubeV(center, {1.0f, 1.0f, 1.0f}, TileColor(tile, x, z));
				if (tile == Type::GLASS) {
					DrawCubeWiresV(center, {1.0f, 1.0f, 1.0f},
					               Color{220, 245, 255, 255});
				}
			}
		}
	}
}

bool Map::isSolid(int x, int y, int z) const {
	if (x < 0 || x >= Width || y < 0 || y >= Height || z < 0 || z >= Length) {
		return false;
	}
	return getTile(x, y, z) != Type::AIR;
}

bool Map::intersectsSolid(float minX, float minY, float minZ,
                          float maxX, float maxY, float maxZ) const {
	for (int x = 0; x < Width; ++x) {
		for (int y = 0; y < Height; ++y) {
			for (int z = 0; z < Length; ++z) {
				if (getTile(x, y, z) == Type::AIR)
					continue;

				// Tile centers are at (x, y, z): horizontal span is +-0.5,
				// while the physics vertical span for layer y is [y - 1, y].
				if (maxX > x - 0.5f && minX < x + 0.5f &&
				    maxY > y - 1.0f && minY < (float)y &&
				    maxZ > z - 0.5f && minZ < z + 0.5f)
					return true;
			}
		}
	}

	return false;
}

bool Map::raycast(const Ray& ray, int& hitX, int& hitY, int& hitZ,
                  Vector3& hitNormal) const {
	float closest = 1e30f;
	bool found = false;

	const float ox = ray.position.x, oy = ray.position.y, oz = ray.position.z;
	const float dx = ray.direction.x, dy = ray.direction.y, dz = ray.direction.z;

	for (int x = 0; x < Width; ++x) {
		for (int y = 0; y < Height; ++y) {
			for (int z = 0; z < Length; ++z) {
				if (getTile(x, y, z) == Type::AIR)
					continue;

				const float min[3] = {x - 0.5f, y - 0.5f, z - 0.5f};
				const float max[3] = {x + 0.5f, y + 0.5f, z + 0.5f};
				const float origin[3] = {ox, oy, oz};
				const float dir[3] = {dx, dy, dz};

				float tMin = 0.0f;
				float tMax = 1e30f;
				int normalAxis = -1;
				float normalSign = 0.0f;
				bool miss = false;

				for (int a = 0; a < 3; ++a) {
					if (std::fabs(dir[a]) < 1e-6f) {
						if (origin[a] < min[a] || origin[a] > max[a]) {
							miss = true;
							break;
						}
						continue;
					}

					const float inv = 1.0f / dir[a];
					float tNear = (min[a] - origin[a]) * inv;
					float tFar = (max[a] - origin[a]) * inv;
					float sign = -1.0f;
					if (tNear > tFar) {
						std::swap(tNear, tFar);
						sign = 1.0f;
					}

					if (tNear > tMin) {
						tMin = tNear;
						normalAxis = a;
						normalSign = sign;
					}
					tMax = std::min(tMax, tFar);
					if (tMin > tMax) {
						miss = true;
						break;
					}
				}

				if (miss || tMax < 0.0f || tMin >= closest)
					continue;

				closest = tMin;
				found = true;
				hitX = x;
				hitY = y;
				hitZ = z;

				hitNormal = {0.0f, 0.0f, 0.0f};
				if (normalAxis == 0)
					hitNormal.x = normalSign;
				else if (normalAxis == 1)
					hitNormal.y = normalSign;
				else if (normalAxis == 2)
					hitNormal.z = normalSign;
			}
		}
	}

	return found;
}

bool Map::destroyBlock(const Ray& ray) {
	int x, y, z;
	Vector3 normal;
	if (!raycast(ray, x, y, z, normal))
		return false;

	setTile(x, y, z, Type::AIR);
	return true;
}

bool Map::placeGlass(const Ray& ray) {
	int x, y, z;
	Vector3 normal;
	if (!raycast(ray, x, y, z, normal))
		return false;

	const int nx = x + (int)std::lround(normal.x);
	const int ny = y + (int)std::lround(normal.y);
	const int nz = z + (int)std::lround(normal.z);

	if (nx < 0 || nx >= Width || ny < 0 || ny >= Height || nz < 0 ||
	    nz >= Length)
		return false;

	if (getTile(nx, ny, nz) != Type::AIR)
		return false;

	setTile(nx, ny, nz, Type::GLASS);
	return true;
}
