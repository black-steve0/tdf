#pragma once

#include "../entity.h"
#include <cereal/types/base_class.hpp>

struct Projectile : Entity {
	template <class Archive>
	void serialize(Archive& ar) {
		ar(cereal::base_class<Entity>(this));
		saves::archiveMutableFields(ar, *this);
	}
};