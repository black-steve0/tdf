#include "player.h"

#include <stdio.h>
#include <iostream>

Player::Player() {
	position = {0, 3, 0};
}

void Player::draw() {
	const auto size = getSize();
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
	const auto size = getSize();
	constexpr float kTileHalfHeight = 0.5f;

	return {
		position.x,
		// tile layers are drawn centered on their index, so layer top is +0.5
		kTileHalfHeight + position.y + size.y * 0.5f,
		position.z
	};
}
