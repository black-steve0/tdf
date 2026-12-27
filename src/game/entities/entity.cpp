#include "entity.h"

void Entity::draw() {
	
}

void Entity::move(Rml::Vector3<float> direction) {
	position += direction;
}
