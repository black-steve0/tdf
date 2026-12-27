#pragma once

#include "RmlUi/Core/Vector3.h"
#include "game/entities/living_entity.h"

struct Player : LivingEntity {
protected:
	Rml::Vector3<float> size = {3.f, 3.f, 3.f};
public:
	Player();

	void draw();
};