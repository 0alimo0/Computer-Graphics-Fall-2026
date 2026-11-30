#pragma once

#include "common/Types.h"

#include <citylab/Context.h>
#include <vector>

namespace team03 {

enum class FurnitureType { Table, Chair, Bookshelf };

struct FurnitureInstance {
    FurnitureType type;
    Vec3 position;

    float rotation = 0.0f;
    float scale = 1.0f;
};

void drawStudyTable();

void drawChair();

void drawFurniture(const std::vector<FurnitureInstance>& furniture);

void registerFurnitureColliders(citylab::Context& ctx, const std::vector<FurnitureInstance>& furniture,
                                const Vec3& origin);

}  // namespace team03
