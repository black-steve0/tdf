#include "entity.h"

#include <algorithm>
#include <cmath>

void Entity::draw() {

}

void Entity::Move(Rml::Vector3<float> velocity) {
	movementBuffer += velocity;
}

bool Entity::collidesWithWorld(const Map& map) const {
	const float halfX = size.x * 0.5f;
	const float halfZ = size.z * 0.5f;

	return map.intersectsSolid(
		position.x - halfX, position.y, position.z - halfZ,
		position.x + halfX, position.y + size.y, position.z + halfZ);
}

void Entity::moveWithCollisions(float& dx, float& dy, float& dz,
                                const Map& map) {
	if (dx != 0.0f) {
		const float oldX = position.x;
		position.x += dx;
		if (collidesWithWorld(map)) {
			position.x = oldX;
			dx = 0.0f;
		}
	}

	if (dz != 0.0f) {
		const float oldZ = position.z;
		position.z += dz;
		if (collidesWithWorld(map)) {
			position.z = oldZ;
			dz = 0.0f;
		}
	}

	if (dy != 0.0f) {
		const float oldY = position.y;
		position.y += dy;
		if (collidesWithWorld(map)) {
			position.y = oldY;
			dy = 0.0f;
		}
	}

	const float minX = -0.5f + size.x * 0.5f;
	const float maxX = Map::getWidth() - 0.5f - size.x * 0.5f;
	const float minZ = -0.5f + size.z * 0.5f;
	const float maxZ = Map::getLength() - 0.5f - size.z * 0.5f;
	position.x = std::clamp(position.x, minX, maxX);
	position.z = std::clamp(position.z, minZ, maxZ);
}

void Entity::update(double deltaTime, const Map& map) {
	const float dt = std::min((float)deltaTime, 0.05f);

	float dx = movementBuffer.x * dt;
	float dy = movementBuffer.y * dt;
	float dz = movementBuffer.z * dt;
	moveWithCollisions(dx, dy, dz, map);

	movementBuffer = {0.0f, 0.0f, 0.0f};
}
