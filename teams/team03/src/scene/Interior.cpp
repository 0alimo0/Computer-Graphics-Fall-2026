#include "Interior.h"

namespace team03 {

namespace {

constexpr float MainFloorSurface = 0.20f;
constexpr float SecondaryFloorSurface = 0.12f;

constexpr float ChairDistance = 1.05f;

// Create one table with two chairs.
void addReadingSet(std::vector<FurnitureInstance>& furniture, float x, float y, float z, float scale, bool turned) {
    const float rotation = turned ? 90.0f : 0.0f;

    const float distance = ChairDistance * scale;

    const float offsetX = turned ? distance : 0.0f;

    const float offsetZ = turned ? 0.0f : distance;

    // Table.
    furniture.push_back({FurnitureType::Table, {x, y, z}, rotation, scale});

    // First chair.
    furniture.push_back({FurnitureType::Chair, {x + offsetX, y, z + offsetZ}, rotation, scale});

    // Second chair.
    furniture.push_back({FurnitureType::Chair, {x - offsetX, y, z - offsetZ}, rotation + 180.0f, scale});
}

}  // namespace

std::vector<FurnitureInstance> createMainLibraryInterior(int floor) {
    std::vector<FurnitureInstance> furniture;

    const float tableXs[] = {-12.0f, -6.0f};

    const float tableZs[] = {-5.0f, 2.0f, 8.0f};

    int index = 0;

    // Six reading sets per floor.
    for (float x : tableXs) {
        for (float z : tableZs) {
            const float scale = 1.0f + 0.1f * ((index + floor) % 2);

            addReadingSet(furniture, x, MainFloorSurface, z, scale, (index + floor) % 2 == 0);

            ++index;
        }
    }

    // Six bookshelves along the rear wall.
    for (int i = 0; i < 6; ++i) {
        furniture.push_back(
            {FurnitureType::Bookshelf, {-14.0f + i * 6.0f, MainFloorSurface, -10.5f}, 0.0f, 0.90f + 0.10f * (i % 3)});
    }

    return furniture;
}

std::vector<FurnitureInstance> createReadingInterior() {
    std::vector<FurnitureInstance> furniture;

    const float tableXs[] = {-5.5f, 5.5f};

    const float tableZs[] = {-6.0f, 0.0f, 6.0f};

    int index = 0;

    for (float x : tableXs) {
        for (float z : tableZs) {
            addReadingSet(furniture, x, SecondaryFloorSurface, z, 1.0f + 0.1f * (index % 2), index % 2 == 0);

            ++index;
        }
    }

    return furniture;
}

std::vector<FurnitureInstance> createChildrenInterior() {
    std::vector<FurnitureInstance> furniture;

    const float tableXs[] = {-5.0f, 5.0f};

    const float tableZs[] = {-4.0f, 3.0f};

    int index = 0;

    // Smaller tables and chairs for children.
    for (float x : tableXs) {
        for (float z : tableZs) {
            addReadingSet(furniture, x, SecondaryFloorSurface, z, 0.75f + 0.05f * (index % 2), index % 2 == 0);

            ++index;
        }
    }

    // Smaller bookshelves.
    for (int i = 0; i < 6; ++i) {
        furniture.push_back({FurnitureType::Bookshelf,
                             {-7.5f + i * 3.0f, SecondaryFloorSurface, -9.5f},
                             0.0f,
                             0.70f + 0.05f * (i % 3)});
    }

    return furniture;
}

}  // namespace team03
