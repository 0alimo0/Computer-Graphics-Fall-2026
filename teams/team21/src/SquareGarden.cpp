#include "SquareGarden.h"
#include "Geometry.h"

namespace team21 {
namespace {

constexpr Color foliage{0.32f, 0.43f, 0.24f};
constexpr Color paleFoliage{0.46f, 0.51f, 0.28f};
constexpr Color soil{0.31f, 0.27f, 0.20f};
constexpr Color water{0.32f, 0.56f, 0.57f};
constexpr Color palePaving{0.76f, 0.71f, 0.61f};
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
        glTranslatef(bed.x + spread, 0.69f, bed.z);
        glScalef(bed.width >= 7 ? 1.48f : 0.84f, plant == 0 ? 1.15f : 0.73f, 0.62f);
        color(plant == 0 ? paleFoliage : foliage);
        citylab::shapes::sphere(1, 10, 6);
        glPopMatrix();
    }
}

void plazaLamp() {
    box(0, 0.14f, 0, 0.46f, 0.28f, 0.46f, baseStone);
    box(0, 1.49f, 0, 0.13f, 2.5f, 0.13f, metal);
    box(0, 2.78f, 0.27f, 0.10f, 0.12f, 0.57f, metal);
    box(0, 2.66f, 0.54f, 0.44f, 0.13f, 0.44f, metal);
    box(0, 2.49f, 0.54f, 0.35f, 0.22f, 0.35f, trim);
    box(0, 2.35f, 0.54f, 0.40f, 0.07f, 0.40f, metal);
}

void fountain() {
    glPushMatrix();
    glTranslatef(fountainX, 0, fountainZ);
    color(baseStone);
    citylab::shapes::cylinder(3.2f, 0.42f, 16);
    glTranslatef(0, 0.42f, 0);
    color(water);
    citylab::shapes::cylinder(2.98f, 0.05f, 16);
    glTranslatef(0, 0.07f, 0);
    color(trim);
    citylab::shapes::torus(3.0f, 0.22f, 24, 8);
    color(stone);
    citylab::shapes::cylinder(0.52f, 0.85f, 12);
    glTranslatef(0, 0.85f, 0);
    color(trim);
    citylab::shapes::cylinder(0.95f, 0.15f, 16);
    glPopMatrix();
}

}  // namespace

void drawSquareGarden() {
    for (const Bed& bed : beds) planter(bed);
    fountain();

    for (float side : {-1.0f, 1.0f}) {
        for (float z : {8.0f, 23.0f, 39.0f}) {
            glPushMatrix();
            glTranslatef(side * 5.5f, 0, z);
            glRotatef(side * -90, 0, 1, 0);
            glScalef(1, z == 8 ? 0.93f : 1.0f, 1);
            plazaLamp();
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
        rectangle(0, 0.026f, 27 + 2.35f * joint, 7.65f, 0.045f, baseStone);
    }
    glPushMatrix();
    glTranslatef(0, 0.027f, 8.0f);
    color(palePaving);
    citylab::shapes::disk(2.25f, 32);
    glTranslatef(0, 0.008f, 0);
    color(baseStone);
    citylab::shapes::disk(1.92f, 32);
    glPopMatrix();
    for (int ray = 0; ray < 8; ++ray) {
        glPushMatrix();
        glTranslatef(0, 0.047f, 8.0f);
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
    // Approximate the round fountain using three overlapping strips.
    for (int strip = -1; strip <= 1; ++strip) {
        const float span = strip == 0 ? 3.17f : 2.40f;
        const float x = fountainX + 1.95f * strip;
        ctx.addCollider({x - 0.99f, 0, fountainZ - span}, {x + 0.99f, 0.69f, fountainZ + span});
    }
}

}  // namespace team21
