#include "Furniture.h"
#include "Bookshelf.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>
#include <cmath>

namespace team03 {

namespace {

constexpr Color SeatColor{0.32f, 0.48f, 0.43f};

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

}  // namespace

void drawStudyTable() {
    // Tabletop.
    drawLocalBox({0.0f, 0.74f, 0.0f}, {1.8f, 0.08f, 0.9f}, colors::LightWood);

    // Four table legs.
    const float legXs[] = {-0.80f, 0.80f};
    const float legZs[] = {-0.35f, 0.35f};

    for (float x : legXs) {
        for (float z : legZs) {
            drawLocalBox({x, 0.35f, z}, {0.08f, 0.70f, 0.08f}, colors::DarkWood);
        }
    }
}

void drawChair() {
    // Seat.
    drawLocalBox({0.0f, 0.46f, 0.0f}, {0.52f, 0.06f, 0.52f}, SeatColor);

    // Four chair legs.
    const float legPositions[] = {-0.20f, 0.20f};

    for (float x : legPositions) {
        for (float z : legPositions) {
            drawLocalBox({x, 0.215f, z}, {0.05f, 0.43f, 0.05f}, colors::DarkWood);
        }
    }

    // Backrest supports.
    for (float x : legPositions) {
        drawLocalBox({x, 0.725f, 0.23f}, {0.05f, 0.47f, 0.05f}, colors::DarkWood);
    }

    // Backrest.
    drawLocalBox({0.0f, 0.84f, 0.25f}, {0.52f, 0.22f, 0.08f}, SeatColor);
}

void drawFurniture(const std::vector<FurnitureInstance>& furniture) {
    for (const auto& item : furniture) {
        glPushMatrix();

        glTranslatef(item.position.x, item.position.y, item.position.z);

        glRotatef(item.rotation, 0.0f, 1.0f, 0.0f);

        glScalef(item.scale, item.scale, item.scale);

        switch (item.type) {
            case FurnitureType::Table: drawStudyTable(); break;

            case FurnitureType::Chair: drawChair(); break;

            case FurnitureType::Bookshelf: drawBookshelf(); break;
        }

        glPopMatrix();
    }
}

void registerFurnitureColliders(citylab::Context& ctx, const std::vector<FurnitureInstance>& furniture,
                                const Vec3& origin) {
    constexpr float Pi = 3.14159265f;

    for (const auto& item : furniture) {
        Vec3 dimensions{};

        switch (item.type) {
            case FurnitureType::Table: dimensions = {1.8f, 0.78f, 0.9f}; break;

            case FurnitureType::Chair: dimensions = {0.52f, 0.96f, 0.60f}; break;

            case FurnitureType::Bookshelf: dimensions = {2.2f, 2.04f, 0.44f}; break;
        }

        const float halfX = dimensions.x * item.scale / 2.0f;

        const float halfZ = dimensions.z * item.scale / 2.0f;

        const float angle = item.rotation * Pi / 180.0f;

        const float c = std::abs(std::cos(angle));
        const float s = std::abs(std::sin(angle));

        const float extentX = halfX * c + halfZ * s;

        const float extentZ = halfX * s + halfZ * c;

        const float x = origin.x + item.position.x;

        const float y = origin.y + item.position.y;

        const float z = origin.z + item.position.z;

        ctx.addCollider({x - extentX, y, z - extentZ}, {x + extentX, y + dimensions.y * item.scale, z + extentZ});
    }
}

}  // namespace team03
