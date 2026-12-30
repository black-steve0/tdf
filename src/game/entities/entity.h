#pragma once

#include "RmlUi/Core/Vector3.h"
#include "../world/map.h"

struct Entity {
protected:
	Rml::Vector3<float> position;
	Rml::Vector3<float> size = {1.0f, 1.0f, 1.0f};
	Rml::Vector3<float> movementBuffer;
	Rml::Vector3<float> direction = {0, 0, -1};
	float speed = 3.f;

	float velocityY = 0.0f;
	float coyoteTimer = 0.0f;

	float shadowHealth = 100.0f;

protected:
	bool collidesWithWorld(const Map& map) const;
	void moveWithCollisions(float& dx, float& dy, float& dz, const Map& map);

public:
	const Rml::Vector3<float>& getPosition() const { return position; }
	void setPosition(const Rml::Vector3<float>& newPosition) { position = newPosition; }

	void update(double deltaTime, const Map& map);

	void Move(Rml::Vector3<float> direction);

	Rml::Vector3<float> getDirection() const { return direction; }
	void setDirection(const Rml::Vector3<float>& newDirection) { direction = newDirection; }

	void draw();

	template <class Archive>
	void serialize(Archive& ar) {
		ar(position.x, position.y, position.z,
		   size.x, size.y, size.z,
		   movementBuffer.x, movementBuffer.y, movementBuffer.z,
		   direction.x, direction.y, direction.z,
		   speed, velocityY, coyoteTimer, shadowHealth);
	}
};
