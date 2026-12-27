#include "model.h"
#include <array>
#include <string>

namespace Models {

    static std::array<Model, (int)Entities::Count> entityModels;

    void Load() {
        const std::string base = GetApplicationDirectory();
        entityModels[(int)Entities::Player] =
            LoadModel((base + "assets/models/player/cube.obj").c_str());
    }

    void Unload() {
        for (auto& model : entityModels)
            UnloadModel(model);
    }

    Model Get(Entities id) {
        return entityModels[(int)id];
    }
}