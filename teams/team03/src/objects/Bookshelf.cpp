#include "Bookshelf.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr Color BookColors[] = {
    {0.70f, 0.28f, 0.22f}, {0.25f, 0.43f, 0.65f}, {0.76f, 0.65f, 0.30f}, {0.30f, 0.55f, 0.36f}, {0.58f, 0.38f, 0.54f}};

constexpr int ShelfCount = 3;
constexpr int BooksPerShelf = 5;

constexpr float ShelfSpacing = 0.62f;

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;

    transform.position = position;
    transform.scale = dimensions;

    drawing::drawBox(transform, color);
}

void drawBook(float x, float width, float height, const Color& color) {
    // Book cover.
    drawLocalBox({x, 0.04f + height / 2.0f, 0.04f}, {width, height, 0.28f}, color);

    // Visible pages on the upper surface.
    drawLocalBox({x, 0.04f + height + 0.005f, 0.025f}, {width - 0.04f, 0.01f, 0.22f}, colors::Paper);
}

void drawShelfRow(int row) {
    // Horizontal shelf board.
    drawLocalBox({0.0f, 0.0f, 0.0f}, {2.04f, 0.08f, 0.44f}, colors::LightWood);

    for (int i = 0; i < BooksPerShelf; ++i) {
        const float x = -0.8f + i * 0.4f;

        const float width = 0.22f + 0.04f * (i % 3);

        const float height = 0.34f + 0.07f * ((i + row) % 3);

        drawBook(x, width, height, BookColors[(i + row) % 5]);
    }
}

}  // namespace

void drawBookshelf() {
    // Left and right side panels.
    for (float x : {-1.06f, 1.06f}) {
        drawLocalBox({x, 1.02f, 0.0f}, {0.08f, 2.04f, 0.44f}, colors::DarkWood);
    }

    // Rear panel.
    drawLocalBox({0.0f, 1.02f, -0.19f}, {2.04f, 2.04f, 0.06f}, colors::DarkWood);

    // Top panel.
    drawLocalBox({0.0f, 2.0f, 0.0f}, {2.04f, 0.08f, 0.44f}, colors::DarkWood);

    // Shelf coordinate systems.
    for (int row = 0; row < ShelfCount; ++row) {
        glPushMatrix();

        glTranslatef(0.0f, 0.12f + row * ShelfSpacing, 0.0f);

        drawShelfRow(row);

        glPopMatrix();
    }
}

}  // namespace team03
