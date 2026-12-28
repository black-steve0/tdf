#include "player.h"

#include <stdio.h>
#include <iostream>

Player::Player() {
	size = {0.8f, 1.8f, 0.8f};
	position = {0, 0, 0};
}

void Player::draw() {
	DrawModelEx(
		Models::Get(Entities::Player),
		getWorldPosition(),
		{0, 1, 0},
		GetYaw(),
		{size.x, size.y, size.z},
		YELLOW
	);
}

Vector3 Player::getWorldPosition() const {
	constexpr float kTileHalfHeight = 0.5f;

	return {
		position.x,
		// tile layers are drawn centered on their index, so layer top is +0.5
		kTileHalfHeight + position.y + size.y * 0.5f,
		position.z
	};
}
