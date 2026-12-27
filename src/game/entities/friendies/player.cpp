#include "player.h"

Player::Player() {
	position = {0, size.y / 2, 0};
}

void Player::draw() {
	DrawModelEx(
		Models::Get(Entities::Player),
		{position.x, position.y, position.z},
		{0, 1, 0},
		GetYaw(),
		{size.x, size.y, size.z},
		YELLOW);
}
