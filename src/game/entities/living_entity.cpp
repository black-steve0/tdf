#include "living_entity.h"

#include <algorithm>
#include <cmath>

void LivingEntity::MoveForward(float multiplier, const Map& map) {
	const float m = airControl(multiplier, map);
	movementBuffer.x += direction.x * speed * m;
	movementBuffer.z += direction.z * speed * m;
}

void LivingEntity::MoveBackward(float multiplier, const Map& map) {
	takeoffMultiplier = std::min(takeoffMultiplier, 1.0f);
	MoveForward(-multiplier*0.7f, map);
}

void LivingEntity::MoveRight(float multiplier, const Map& map) {
	const float m = airControl(multiplier, map);
	movementBuffer.x -= direction.z * speed * m;
	movementBuffer.z += direction.x * speed * m;
}

void LivingEntity::MoveLeft(float multiplier, const Map& map) {
	MoveRight(-multiplier, map);
}

void LivingEntity::Jump() {
	jumpBuffer = kJumpBufferTime;
}

void LivingEntity::StopJump() {
	if (velocityY > 0.0f)
		velocityY *= 0.5f;  // releasing early gives a shorter hop
}

bool LivingEntity::isAirborne(const Map& map) const {
	constexpr float eps = 0.001f;
	const float halfX = size.x * 0.5f - eps;
	const float halfZ = size.z * 0.5f - eps;

	auto toTile = [](float v) { return (int)std::floor(v + 0.5f); };

	const int y = toTile(position.y + 0.5f - eps);  // layer just below the feet

	for (int x = toTile(position.x - halfX); x <= toTile(position.x + halfX); x++)
		for (int z = toTile(position.z - halfZ); z <= toTile(position.z + halfZ); z++)
			if (map.isSolid(x, y, z))
				return false;

	return true;
}


float LivingEntity::airControl(float multiplier, const Map& map) {
	const float m = isAirborne(map)
		? std::copysign(takeoffMultiplier, multiplier)
		: multiplier;
	frameMultiplier = std::max(frameMultiplier, std::abs(m));
	return m;
}

void LivingEntity::update(double deltaTime, const Map& map) {
	const float dt = std::min((float)deltaTime, 0.05f);

	const float length = std::hypot(movementBuffer.x, movementBuffer.z);
	const float maxSpeed = speed * frameMultiplier;
	if (frameMultiplier > 0.0f && length > maxSpeed) {
		movementBuffer.x *= maxSpeed / length;
		movementBuffer.z *= maxSpeed / length;
	}

	// horizontal
	if (!isAirborne(map) || frameMultiplier > 0.0f) {
		momentumX = movementBuffer.x;
		momentumZ = movementBuffer.z;
	} else {
		const float drag = std::pow(kAirDrag, dt * 20.0f);
		momentumX *= drag;
		momentumZ *= drag;
	}
	float moveX = momentumX * dt;
	float moveY = 0.0f;
	float moveZ = momentumZ * dt;
	moveWithCollisions(moveX, moveY, moveZ, map);
	if (moveX == 0.0f)
		momentumX = 0.0f;
	if (moveZ == 0.0f)
		momentumZ = 0.0f;

	movementBuffer = {0.0f, 0.0f, 0.0f};

	// vertical
	const bool grounded = velocityY <= 0.0f && !isAirborne(map);
	if (grounded) {
		position.y = std::round(position.y);
		velocityY = 0.0f;
		coyoteTimer = kCoyoteTime;
		takeoffMultiplier = frameMultiplier > 0.0f ? frameMultiplier : 1.0f;
	} else {
		coyoteTimer -= dt;
	}
	frameMultiplier = 0.0f;

	const bool jumping = jumpBuffer > 0.0f && coyoteTimer > 0.0f;
	jumpBuffer -= dt;

	if (jumping) {
		velocityY = kJumpSpeed;
		jumpBuffer = coyoteTimer = 0.0f;
	} else if (grounded) {
		return;
	}

	const int steps = 1 + (int)(std::abs(velocityY) * dt / 0.4f);
	const float h = dt / steps;

	for (int i = 0; i < steps; i++) {
		const float g = kGravity * (velocityY < 0.0f ? kFallMultiplier : 1.0f);

		const float oldY = position.y;
		position.y += velocityY * h - 0.5f * g * h * h;
		velocityY = std::max(velocityY - g * h, -kMaxFallSpeed);

		if (velocityY > 0.0f && collidesWithWorld(map)) {
			position.y = oldY;
			velocityY = 0.0f;
			break;
		}

		if (velocityY <= 0.0f && !isAirborne(map)) {
			position.y = std::round(position.y);
			velocityY = 0.0f;
			break;
		}
	}
}
