#pragma once

#include <raylib.h>
#include "entities/entityModel.cpp"
// #include "buildings/building.h"
// #include "items/item.h"

namespace Models {
	void Load();
    void Unload();

    Model Get(Entities id);
    // Model Get(BUILDING id);
    // Model Get(ITEM id);
}
