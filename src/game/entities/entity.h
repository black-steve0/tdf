#pragma once

#include "RmlUi/Core/Vector3.h"

struct Entity {
protected:	
	Rml::Vector3<float> position;
	Rml::Vector3<float> movementBuffer;
	Rml::Vector3<float> direction = {0, 0, -1};
	float speed = 0.25f;

public:	
	const Rml::Vector3<float>& getPosition() const { return position; }

	void update();
	
	void Move(Rml::Vector3<float> direction);
	void MoveForward();
	void MoveBackward();
	void MoveLeft();
	void MoveRight();
	void Jump();

	Rml::Vector3<float> getDirection() const { return direction; }
	void setDirection(const Rml::Vector3<float>& newDirection) { direction = newDirection; }

	void draw();
};