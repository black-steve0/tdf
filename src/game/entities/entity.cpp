#include "entity.h"

#include <algorithm>
#include <cmath>

void Entity::draw() {

}

void Entity::Move(Rml::Vector3<float> velocity) {
	movementBuffer += velocity;
}

bool Entity::collidesWithWorld(const Map& map) const {
	const auto size = getCollisionSize();
	const float halfX = size.x * 0.5f;
	const float halfZ = size.z * 0.5f;

	return map.intersectsSolid(
		position.x - halfX, position.y, position.z - halfZ,
		position.x + halfX, position.y + size.y, position.z + halfZ);
}

void Entity::moveWithCollisions(float& dx, float& dy, float& dz, const Map& map) {
	const auto size = getCollisionSize();
	auto moveHorizontal = [&](float& coordinate, float& delta) {
		if (delta == 0.0f)
			return;

		const float start = coordinate;
		coordinate += delta;
		if (!collidesWithWorld(map))
			return;

		coordinate = start;
		if (!collidesWithWorld(map)) {
			// Find the part of this step that fits before reaching the wall.
			float clear = 0.0f;
			float blocked = 1.0f;
			for (int i = 0; i < 8; ++i) {
				const float fraction = (clear + blocked) * 0.5f;
				coordinate = start + delta * fraction;
				if (collidesWithWorld(map))
					blocked = fraction;
				else
					clear = fraction;
			}
			coordinate = start + delta * clear;
		}
		delta = 0.0f;
	};
	moveHorizontal(position.x, dx);
	moveHorizontal(position.z, dz);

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
