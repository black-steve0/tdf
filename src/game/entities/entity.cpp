#include "entity.h"
#include <cmath>
#include <iostream>

void Entity::draw() {
	
}

void Entity::Move(Rml::Vector3<float> direction) {
	movementBuffer += direction;
}

void Entity::MoveForward() {
	movementBuffer.x += direction.x * speed;
	movementBuffer.z += direction.z * speed;
}

void Entity::MoveBackward() {
	movementBuffer.x -= direction.x * speed;
	movementBuffer.z -= direction.z * speed;
}

void Entity::MoveLeft() {
	movementBuffer.x += direction.z * speed;
	movementBuffer.z -= direction.x * speed;
}

void Entity::MoveRight() {
	movementBuffer.x -= direction.z * speed;
	movementBuffer.z += direction.x * speed;
}

void Entity::Jump() {
	movementBuffer.y += speed;
}

void Entity::update() {
	Rml::Vector3<float> move = movementBuffer;
	position += move;
	movementBuffer -= move;
}

