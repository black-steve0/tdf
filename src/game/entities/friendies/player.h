#pragma once

#include <cmath>

#include "RmlUi/Core/Vector3.h"
#include "game/entities/living_entity.h"

#include "render/models/model.h"


struct Player : LivingEntity {
protected:
	Rml::Vector3<float> getCollisionSize() const override {
		const auto size = getSize();
		constexpr float inset = 0.02f; // Per horizontal face.
		return {size.x - 2.0f * inset, size.y, size.z - 2.0f * inset};
	}

	float GetYaw() const {
	    const float length = std::sqrt(direction.x * direction.x +
	                                  direction.z * direction.z);
	    if (length < 0.0001f)
	        return 0.0f;

	    // The cube model faces -Z by default. Rotate it so its front points
	    // along the player's facing direction.
	    return atan2f(-direction.x, -direction.z) * RAD2DEG;
	}
public:
	Player();
	
	Rml::Vector3<float> getSize() const override { return {0.8f, 1.8f, 0.8f}; }
	Vector3 getWorldPosition() const;  // centre of the player's cube

	void draw();

	template <class Archive>
	void serialize(Archive& ar) {
		ar(cereal::base_class<LivingEntity>(this));
		saves::archiveMutableFields(ar, *this);
	}
};
