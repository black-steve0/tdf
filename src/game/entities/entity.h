#pragma once

#include "RmlUi/Core/Vector3.h"

struct Entity {
	Rml::Vector3<float> position;

	void draw();
	void move(Rml::Vector3<float> direction);
};