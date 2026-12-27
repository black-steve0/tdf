#include "player.h"
#include "raylib.h"

Player::Player() {
	position = {0, size.y/2, 0};
}

void Player::draw() {
	DrawCubeV(
		{position.x, position.y, position.z},
		{size.x, size.y, size.z},
		YELLOW);
	DrawCubeWiresV(
		{position.x, position.y, position.z},
		{size.x, size.y, size.z},
		BLACK);
	
}