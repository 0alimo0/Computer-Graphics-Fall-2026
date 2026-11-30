#include "Bookshelf.h"

#include "common/Drawing.h"

#include <algorithm>

namespace team03 {

namespace {

void drawLocalBox(const Vec3& position, const Vec3& dimensions, const Color& color) {
    Transform transform;
    transform.position = position;
    transform.scale = dimensions;
    drawing::drawBox(transform, color);
}

void drawBookRow(float left, float right, float y, float z, float height, float depth,
                 const BookshelfPalette& palette) {
    const Color colors[] = {palette.bookColorA, palette.bookColorB, palette.bookColorC, palette.bookColorD};

    const float widths[] = {0.09f, 0.11f, 0.08f, 0.13f, 0.10f, 0.12f, 0.09f, 0.10f, 0.14f, 0.08f, 0.11f, 0.09f};

    float x = left;
    int index = 0;

    while (x + 0.08f < right) {
        const float width = widths[index % 12];
        const float h = height - 0.02f * (index % 3);

        if (x + width > right) {
            break;
        }

        drawLocalBox({x + width / 2.0f, y + h / 2.0f, z}, {width, h, depth}, colors[index % 4]);

        x += width + 0.02f;
        ++index;
    }
}

void drawDisplayedBooks(float left, float right, float y, float z, const BookshelfPalette& palette) {
    const float coverWidth = 0.34f;
    const float coverHeight = 0.42f;
    const float coverDepth = 0.06f;

    float x = left;

    int i = 0;
    while (x + coverWidth < right) {
        const Color color = (i % 4 == 0)   ? palette.bookColorA
                            : (i % 4 == 1) ? palette.bookColorB
                            : (i % 4 == 2) ? palette.bookColorC
                                           : palette.bookColorD;

        drawLocalBox({x + coverWidth / 2.0f, y + coverHeight / 2.0f, z}, {coverWidth, coverHeight, coverDepth}, color);

        x += coverWidth + 0.10f;
        ++i;
    }
}

}  // namespace

void drawTallBookshelf(const Transform& transform, const BookshelfPalette& palette) {
    const float width = transform.scale.x;
    const float height = transform.scale.y;
    const float depth = transform.scale.z;

    constexpr float sideThickness = 0.08f;
    constexpr float shelfThickness = 0.07f;
    constexpr float backThickness = 0.04f;

    glPushMatrix();

    glTranslatef(transform.position.x, transform.position.y, transform.position.z);

    // Side panels.
    drawLocalBox({-width / 2.0f + sideThickness / 2.0f, height / 2.0f, 0.0f}, {sideThickness, height, depth},
                 palette.bodyColor);

    drawLocalBox({width / 2.0f - sideThickness / 2.0f, height / 2.0f, 0.0f}, {sideThickness, height, depth},
                 palette.bodyColor);

    // Back panel.
    drawLocalBox({0.0f, height / 2.0f, -depth / 2.0f + backThickness / 2.0f},
                 {width - 2.0f * sideThickness, height, backThickness}, palette.bodyColor);

    // Top and bottom.
    drawLocalBox({0.0f, shelfThickness / 2.0f, 0.0f}, {width, shelfThickness, depth}, palette.shelfColor);

    drawLocalBox({0.0f, height - shelfThickness / 2.0f, 0.0f}, {width, shelfThickness, depth}, palette.shelfColor);

    // Inner shelves + books.
    const float innerBottom = shelfThickness;
    const float innerTop = height - shelfThickness;
    const float usableHeight = innerTop - innerBottom;
    const int shelfCount = 4;
    const float gap = usableHeight / shelfCount;

    for (int i = 1; i < shelfCount; ++i) {
        const float y = innerBottom + i * gap;

        drawLocalBox({0.0f, y, 0.0f}, {width - 2.0f * sideThickness, shelfThickness, depth - 0.02f},
                     palette.shelfColor);
    }

    for (int i = 0; i < shelfCount; ++i) {
        const float shelfBase = innerBottom + i * gap;
        drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, shelfBase + 0.02f, 0.06f, gap - 0.12f, 0.18f, palette);
    }

    glPopMatrix();
}

void drawLowBookshelf(const Transform& transform, const BookshelfPalette& palette) {
    const float width = transform.scale.x;
    const float height = transform.scale.y;
    const float depth = transform.scale.z;

    constexpr float sideThickness = 0.08f;
    constexpr float shelfThickness = 0.07f;
    constexpr float backThickness = 0.04f;

    glPushMatrix();

    glTranslatef(transform.position.x, transform.position.y, transform.position.z);

    // Body.
    drawLocalBox({-width / 2.0f + sideThickness / 2.0f, height / 2.0f, 0.0f}, {sideThickness, height, depth},
                 palette.bodyColor);

    drawLocalBox({width / 2.0f - sideThickness / 2.0f, height / 2.0f, 0.0f}, {sideThickness, height, depth},
                 palette.bodyColor);

    drawLocalBox({0.0f, height / 2.0f, -depth / 2.0f + backThickness / 2.0f},
                 {width - 2.0f * sideThickness, height, backThickness}, palette.bodyColor);

    drawLocalBox({0.0f, shelfThickness / 2.0f, 0.0f}, {width, shelfThickness, depth}, palette.shelfColor);

    drawLocalBox({0.0f, height - shelfThickness / 2.0f, 0.0f}, {width, shelfThickness, depth}, palette.shelfColor);

    // Middle shelf.
    const float middleY = height * 0.52f;
    drawLocalBox({0.0f, middleY, 0.0f}, {width - 2.0f * sideThickness, shelfThickness, depth - 0.02f},
                 palette.shelfColor);

    // Lower books.
    drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, 0.10f, 0.07f, 0.34f, 0.17f, palette);

    // Upper books.
    drawBookRow(-width / 2.0f + 0.14f, width / 2.0f - 0.14f, middleY + 0.05f, 0.07f, 0.30f, 0.16f, palette);

    // Front display books on top.
    drawDisplayedBooks(-width / 2.0f + 0.28f, width / 2.0f - 0.28f, height + 0.02f, depth / 2.0f - 0.08f, palette);

    glPopMatrix();
}

void registerBookshelfCollider(citylab::Context& ctx, const Transform& transform, const Vec3& origin) {
    ctx.addCollider({origin.x + transform.position.x - transform.scale.x / 2.0f, origin.y + transform.position.y,
                     origin.z + transform.position.z - transform.scale.z / 2.0f},
                    {origin.x + transform.position.x + transform.scale.x / 2.0f,
                     origin.y + transform.position.y + transform.scale.y,
                     origin.z + transform.position.z + transform.scale.z / 2.0f});
}

}  // namespace team03
