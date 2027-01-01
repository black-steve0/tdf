#pragma once

#include "entity.h"
#include <cereal/types/base_class.hpp>

struct LivingEntity : Entity {
protected:
	int health = 100;
	static constexpr float sprintMultiplier = 2.5f;

	float jumpBuffer = 0.0f;

	bool isAirborne(const Map& map) const;

	float frameMultiplier = 0.0f;  // fastest multiplier used this frame
	float takeoffMultiplier = 1.3f;  // locked in while airborne
	static constexpr float kJumpHeight = 1.25f;  // tiles
	static constexpr float kTimeToApex = 0.4f;   // seconds
	static constexpr float kGravity = 2.0f * kJumpHeight / (kTimeToApex * kTimeToApex);
	static constexpr float kJumpSpeed = 2.0f * kJumpHeight / kTimeToApex;
	static constexpr float kFallMultiplier = 1.6f;
	static constexpr float kMaxFallSpeed = 20.0f;
	static constexpr float kCoyoteTime = 0.1f;
	static constexpr float kJumpBufferTime = 0.1f;
	float momentumX = 0.0f;
	float momentumZ = 0.0f;
	static constexpr float kAirDrag = 0.91f;  // speed kept per 1/20 s; lower = slows faster

	float airControl(float multiplier, const Map& map);
public:

	void MoveForward(float multiplier, const Map& map);
	void MoveBackward(float multiplier, const Map& map);
	void MoveLeft(float multiplier, const Map& map);
	void MoveRight(float multiplier, const Map& map);
	void Jump();
	void StopJump();

	void update(double deltaTime, const Map& map);

	template <class Archive>
	void serialize(Archive& ar) {
		ar(cereal::base_class<Entity>(this));

		if (saves::isVersion2Archive(ar))
			ar(health);
		else
			saves::archiveMutableFields(ar, *this);
	}
};
