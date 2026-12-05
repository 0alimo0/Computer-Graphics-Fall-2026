#include "SquareGarden.h"
#include "Geometry.h"

namespace team21 {
namespace {

constexpr Color foliage{0.32f, 0.43f, 0.24f};
constexpr Color paleFoliage{0.46f, 0.51f, 0.28f};
constexpr Color soil{0.31f, 0.27f, 0.20f};
constexpr Color water{0.32f, 0.56f, 0.57f};
constexpr Color palePaving{0.76f, 0.71f, 0.61f};
constexpr Color borderPaving{0.57f, 0.51f, 0.44f};
constexpr Color cypressGreen{0.19f, 0.33f, 0.24f};
constexpr Color flowerYellow{0.80f, 0.58f, 0.23f};
constexpr Color flowerRed{0.56f, 0.29f, 0.31f};
constexpr float fountainX = -11.5f, fountainZ = 11.0f;

struct Bed {
    float x, z, width, depth;
};

constexpr Bed beds[] = {
    {-12.5f, 43.5f, 7.5f, 3.2f}, {12.5f, 43.5f, 7.5f, 3.2f},
    {-25.0f, 45.0f, 12.0f, 3.3f}, {25.0f, 45.0f, 12.0f, 3.3f},
    {-21.0f, 7.5f, 5.0f, 7.0f}, {21.0f, 7.5f, 5.0f, 7.0f},
    {-32.0f, 0.0f, 4.2f, 12.0f}, {32.0f, 0.0f, 4.2f, 12.0f},
    {-31.0f, -14.0f, 4.0f, 8.5f}, {31.0f, -14.0f, 4.0f, 8.5f},
    {-27.0f, -34.0f, 9.0f, 7.0f}, {27.0f, -34.0f, 9.0f, 7.0f},
    {-7.5f, -35.0f, 7.0f, 8.0f}, {7.5f, -35.0f, 7.0f, 8.0f},
};

void planter(const Bed& bed) {
    box(bed.x, 0.28f, bed.z, bed.width, 0.56f, bed.depth, baseStone);
    box(bed.x, 0.56f, bed.z, bed.width + 0.13f, 0.12f, bed.depth + 0.13f, trim);
    rectangle(bed.x, 0.625f, bed.z, bed.width - 0.35f, bed.depth - 0.35f, soil);
    for (int plant = -1; plant <= 1; ++plant) {
        const float spread = 0.27f * bed.width * plant;
        glPushMatrix();
        glTranslatef(bed.x + spread, 0.95f, bed.z);
        glScalef(bed.width >= 7 ? 1.48f : 0.84f, plant == 0 ? 1.15f : 0.73f, 0.62f);
        color(plant == 0 ? paleFoliage : foliage);
        citylab::shapes::sphere(1, 8, 5);
        glPopMatrix();
    }
    glNormal3f(0, 1, 0);
    glBegin(GL_TRIANGLES);
    for (float side : {-1.0f, 1.0f}) {
        for (int flower = -2; flower <= 2; ++flower) {
            const float x = bed.x + flower * bed.width / 7;
            const float z = bed.z + side * (bed.depth / 2 - 0.36f);
            color(flower % 2 == 0 ? flowerYellow : flowerRed);
            glVertex3f(x - 0.15f, 0.68f, z - 0.12f);
            glVertex3f(x, 0.84f, z);
            glVertex3f(x + 0.15f, 0.68f, z - 0.12f);
            glVertex3f(x - 0.15f, 0.68f, z + 0.12f);
            glVertex3f(x + 0.15f, 0.68f, z + 0.12f);
            glVertex3f(x, 0.84f, z);
        }
    }
    glEnd();
}

void plazaLamp(bool night) {
    box(0, 0.14f, 0, 0.46f, 0.28f, 0.46f, baseStone);
    box(0, 1.49f, 0, 0.13f, 2.5f, 0.13f, metal);
    box(0, 2.78f, 0.27f, 0.10f, 0.12f, 0.57f, metal);
    box(0, 2.66f, 0.54f, 0.44f, 0.13f, 0.44f, metal);
    if (night) emission({0.77f, 0.57f, 0.29f});
    box(0, 2.49f, 0.54f, 0.35f, 0.22f, 0.35f, trim);
    if (night) emission({});
    box(0, 2.35f, 0.54f, 0.40f, 0.07f, 0.40f, metal);
}

void fountain(bool night) {
    glPushMatrix();
    glTranslatef(fountainX, 0.055f, fountainZ);
    color(baseStone);
    citylab::shapes::cylinder(3.2f, 0.29f, 18);
    glTranslatef(0, 0.29f, 0);
    color(stone);
    citylab::shapes::cylinder(3.06f, 0.16f, 18);
    glTranslatef(0, 0.16f, 0);
    color(water);
    citylab::shapes::cylinder(2.93f, 0.04f, 18);
    glTranslatef(0, 0.07f, 0);
    color(trim);
    citylab::shapes::torus(2.94f, 0.18f, 20, 6);
    color(stone);
    citylab::shapes::cylinder(0.52f, 0.81f, 12);
    glTranslatef(0, 0.70f, 0);
    color(baseStone);
    citylab::shapes::cylinder(0.84f, 0.13f, 14);
    glTranslatef(0, 0.13f, 0);
    color(trim);
    citylab::shapes::torus(0.73f, 0.13f, 16, 5);
    color(water);
    if (night) emission({0.025f, 0.075f, 0.08f});
    citylab::shapes::cylinder(0.68f, 0.025f, 14);
    if (night) emission({});
    glPopMatrix();
}

void cypress(float x, float z, float height) {
    glPushMatrix();
    glTranslatef(x, 0.52f, z);
    color(soil);
    citylab::shapes::cylinder(0.14f, height * 0.25f, 6);
    glTranslatef(0, height * 0.39f, 0);
    glScalef(0.67f, height * 0.33f, 0.64f);
    color(cypressGreen);
    citylab::shapes::sphere(1, 8, 6);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(x, 0.52f + height * 0.55f, z);
    color(foliage);
    citylab::shapes::cone(0.56f, height * 0.47f, 8);
    glPopMatrix();
}

void ironRailing(float x, float z, float width) {
    glPushMatrix();
    glTranslatef(x, 0, z);
    box(0, 0.15f, 0, width + 0.32f, 0.30f, 0.37f, baseStone);
    for (float side : {-1.0f, 1.0f}) {
        box(side * width / 2, 0.66f, 0, 0.52f, 1.32f, 0.58f, stone);
        box(side * width / 2, 1.31f, 0, 0.67f, 0.14f, 0.70f, trim);
    }
    for (float y : {0.50f, 0.99f}) box(0, y, 0, width, 0.055f, 0.075f, metal);
    color(metal);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    for (int bar = -12; bar <= 12; ++bar) {
        const float u = width * bar / 26.0f;
        glVertex3f(u - 0.018f, 0.30f, 0);
        glVertex3f(u + 0.018f, 0.30f, 0);
        glVertex3f(u + 0.018f, 1.14f, 0);
        glVertex3f(u - 0.018f, 1.14f, 0);
    }
    glEnd();
    glBegin(GL_TRIANGLES);
    for (int bar = -12; bar <= 12; ++bar) {
        const float u = width * bar / 26.0f;
        glVertex3f(u - 0.067f, 1.11f, 0);
        glVertex3f(u + 0.067f, 1.11f, 0);
        glVertex3f(u, 1.23f, 0);
    }
    glEnd();
    glPopMatrix();
}

}  // namespace

void drawSquareGarden(bool night) {
    for (const Bed& bed : beds) planter(bed);
    fountain(night);
    for (float side : {-1.0f, 1.0f}) {
        cypress(side * 21, 6.1f, 4.7f);
        cypress(side * 32, -2.0f, 5.2f);
        cypress(side * 27, -33.0f, 5.2f);
        cypress(side * 7.5f, -35.0f, 4.0f);
        ironRailing(side * 25.0f, 47.15f, 16.0f);

        // Dark stone borders lead from the crosswalk to the palace stair.
        rectangle(side * 4.02f, 0.061f, 12.8f, 0.28f, 24.9f, borderPaving);
        for (float z : {2.30f, 22.50f}) {
            rectangle(side * 11.6f, 0.063f, z, 14.7f, 0.32f, borderPaving);
        }
    }

    for (float side : {-1.0f, 1.0f}) {
        for (float z : {8.0f, 23.0f, 39.0f}) {
            glPushMatrix();
            glTranslatef(side * 5.5f, 0, z);
            glRotatef(side * -90, 0, 1, 0);
            glScalef(1, z == 8 ? 0.93f : 1.0f, 1);
            plazaLamp(night);
            glPopMatrix();
        }
        for (float z : {4.0f, -5.0f, -14.0f}) {
            glPushMatrix();
            glTranslatef(side * 29, 0, z);
            glRotatef(side * -90, 0, 1, 0);
            citylab::props::bench();
            glPopMatrix();
        }
    }

    // Stone joints on the gate axis and a circular inlay in the forecourt.
    for (int joint = 0; joint < 10; ++joint) {
        rectangle(0, 0.105f, 27 + 2.35f * joint, 7.65f, 0.045f, baseStone);
    }
    glPushMatrix();
    glTranslatef(0, 0.068f, 8.0f);
    color(palePaving);
    citylab::shapes::disk(2.25f, 32);
    glTranslatef(0, 0.014f, 0);
    color(baseStone);
    citylab::shapes::disk(1.92f, 32);
    glPopMatrix();
    for (int ray = 0; ray < 8; ++ray) {
        glPushMatrix();
        glTranslatef(0, 0.094f, 8.0f);
        glRotatef(45.0f * ray, 0, 1, 0);
        color(palePaving);
        glNormal3f(0, 1, 0);
        glBegin(GL_TRIANGLES);
        glVertex3f(-0.15f, 0, 0.21f); glVertex3f(0, 0, 1.67f); glVertex3f(0.15f, 0, 0.21f);
        glEnd();
        glPopMatrix();
    }
}

void addGardenColliders(citylab::Context& ctx) {
    for (const Bed& bed : beds) {
        ctx.addCollider({bed.x - bed.width / 2, 0, bed.z - bed.depth / 2},
                        {bed.x + bed.width / 2, 0.62f, bed.z + bed.depth / 2});
    }
    for (float side : {-1.0f, 1.0f}) {
        ctx.addCollider({side * 25 - 8.27f, 0, 46.86f}, {side * 25 + 8.27f, 1.38f, 47.44f});
    }
    // Approximate the round fountain using three overlapping strips.
    for (int strip = -1; strip <= 1; ++strip) {
        const float span = strip == 0 ? 3.17f : 2.40f;
        const float x = fountainX + 1.95f * strip;
        ctx.addCollider({x - 0.99f, 0, fountainZ - span}, {x + 0.99f, 0.69f, fountainZ + span});
    }
}

}  // namespace team21
