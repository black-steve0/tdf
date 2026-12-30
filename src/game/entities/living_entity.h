#pragma once

#include "entity.h"
#include <cereal/types/base_class.hpp>

struct LivingEntity : Entity {
protected:
	int health = 100;
	float sprintMultiplier = 2.5;

	float jumpBuffer = 0.0f;

	bool isAirborne(const Map& map) const;

	float frameMultiplier = 0.0f;  // fastest multiplier used this frame
	float takeoffMultiplier = 1.3f;  // locked in while airborne
	float kJumpHeight = 1.5f;  // tiles
	float kTimeToApex = 0.4f;   // seconds
	float kGravity = 2.0f * kJumpHeight / (kTimeToApex * kTimeToApex);
	float kJumpSpeed = 2.0f * kJumpHeight / kTimeToApex;
	float kFallMultiplier = 1.6f;
	float kMaxFallSpeed = 20.0f;
	float kCoyoteTime = 0.1f;
	float kJumpBufferTime = 0.1f;
	float momentumX = 0.0f;
	float momentumZ = 0.0f;
	float kAirDrag = 0.91f;  // speed kept per 1/20 s; lower = slows faster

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
		ar(cereal::base_class<Entity>(this),
		   health, sprintMultiplier, jumpBuffer, frameMultiplier,
		   takeoffMultiplier, kJumpHeight, kTimeToApex, kGravity, kJumpSpeed,
		   kFallMultiplier, kMaxFallSpeed, kCoyoteTime, kJumpBufferTime,
		   momentumX, momentumZ, kAirDrag);
	}
};
