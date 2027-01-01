#pragma once

#include "RmlUi/Core/Vector3.h"
#include "../world/map.h"
#include "resources/save.h"
#include "resources/save_fields.h"

struct Entity {
protected:
	// Declaration order is the binary save order.
	Rml::Vector3<float> position;
	Rml::Vector3<float> direction = {0, 0, -1};
	float velocityY = 0.0f;
	Rml::Vector3<float> movementBuffer;
	float coyoteTimer = 0.0f;
	float shadowHealth = 100.0f;

	static constexpr float speed = 3.0f;

protected:
	virtual Rml::Vector3<float> getCollisionSize() const { return getSize(); }
	bool collidesWithWorld(const Map& map) const;
	void moveWithCollisions(float& dx, float& dy, float& dz, const Map& map);

public:
	virtual ~Entity() = default;
	virtual Rml::Vector3<float> getSize() const { return {1.0f, 1.0f, 1.0f}; }

	const Rml::Vector3<float>& getPosition() const { return position; }
	void setPosition(const Rml::Vector3<float>& newPosition) { position = newPosition; }

	void update(double deltaTime, const Map& map);

	void Move(Rml::Vector3<float> direction);

	Rml::Vector3<float> getDirection() const { return direction; }
	void setDirection(const Rml::Vector3<float>& newDirection) { direction = newDirection; }

	void draw();

	template <class Archive>
	void serialize(Archive& ar) {

		if (saves::isVersion2Archive(ar))
			ar(position.x, position.y, position.z, direction.x, direction.y, direction.z, velocityY);
		else
			saves::archiveMutableFields(ar, *this);
	}
};
