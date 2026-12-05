#include "CivicBuildings.h"
#include "Geometry.h"

namespace team21 {
namespace {

constexpr float pavilionX = 25.0f;
constexpr float pavilionZ = 27.0f;
constexpr Color cedar{0.42f, 0.26f, 0.17f};
constexpr Color copper{0.27f, 0.43f, 0.41f};

void museumLid() {
    // Chamfer the front edge of the display lid in its own coordinates.
    color(copper);
    glBegin(GL_QUADS);
    glNormal3f(0, 0, -1);
    glVertex3f(-1, -0.10f, -0.5f); glVertex3f(-1, 0.10f, -0.5f);
    glVertex3f(1, 0.10f, -0.5f); glVertex3f(1, -0.10f, -0.5f);
    glNormal3f(0, 1, 0);
    glVertex3f(-1, 0.10f, 0.35f); glVertex3f(1, 0.10f, 0.35f);
    glVertex3f(1, 0.10f, -0.5f); glVertex3f(-1, 0.10f, -0.5f);
    glNormal3f(0, 0.5f, 1);
    glVertex3f(-1, -0.10f, 0.5f); glVertex3f(1, -0.10f, 0.5f);
    glVertex3f(1, 0.10f, 0.35f); glVertex3f(-1, 0.10f, 0.35f);
    glNormal3f(0, -1, 0);
    glVertex3f(-1, -0.10f, -0.5f); glVertex3f(1, -0.10f, -0.5f);
    glVertex3f(1, -0.10f, 0.5f); glVertex3f(-1, -0.10f, 0.5f);
    glNormal3f(1, 0, 0);
    glVertex3f(1, -0.10f, -0.5f); glVertex3f(1, 0.10f, -0.5f);
    glVertex3f(1, 0.10f, 0.35f); glVertex3f(1, -0.10f, 0.5f);
    glNormal3f(-1, 0, 0);
    glVertex3f(-1, -0.10f, 0.5f); glVertex3f(-1, 0.10f, 0.35f);
    glVertex3f(-1, 0.10f, -0.5f); glVertex3f(-1, -0.10f, -0.5f);
    glEnd();
    box(0.0f, 0.111f, -0.07f, 1.77f, 0.026f, 0.66f, metal);
    box(0.0f, 0.131f, -0.08f, 1.56f, 0.024f, 0.51f, trim);
    for (float x : {-0.41f, 0.0f, 0.41f}) {
        box(x, 0.149f, -0.05f, 0.23f, 0.016f, 0.29f, cedar);
    }
}

void outdoorDisplay() {
    box(0, 0.12f, 0, 2.45f, 0.24f, 1.6f, baseStone);
    box(0, 0.52f, 0, 1.55f, 0.8f, 0.78f, stone);
    box(0, 0.98f, 0.37f, 1.52f, 0.14f, 0.21f, metal);
    for (float x : {-0.57f, 0.57f}) {
        box(x, 1.17f, -0.21f, 0.105f, 0.54f, 0.105f, metal);
    }
    glPushMatrix();
    glTranslatef(0, 1.13f, 0);
    constexpr float hingeZ = 0.5f;
    glTranslatef(0, 0, hingeZ);  // T(p)
    glRotatef(30, 1, 0, 0);     // R
    glTranslatef(0, 0, -hingeZ); // T(-p)
    museumLid();
    glPopMatrix();
}

void serviceDoor() {
    glPushMatrix();
    glTranslatef(0.50f, 0, 0.17f);
    constexpr float hingeX = 0.5f;
    glTranslatef(hingeX, 0, 0);  // T(p)
    glRotatef(35, 0, 1, 0);      // R
    glTranslatef(-hingeX, 0, 0); // T(-p)
    box(0, 1.14f, 0, 1, 2.28f, 0.10f, cedar);
    box(0, 1.37f, 0.062f, 0.71f, 1.05f, 0.036f, glass);
    box(-0.31f, 1.05f, 0.09f, 0.18f, 0.065f, 0.067f, trim);
    glPopMatrix();
}

void pavilion(float x, bool museum, bool night) {
    glPushMatrix();
    glTranslatef(x, 0, pavilionZ);
    const Color accent = museum ? copper : cedar;
    box(0, 0.16f, 0, 14.5f, 0.32f, 9.5f, baseStone);
    if (night) emission(warmWhite(0.10f));
    box(0, 2.24f, 0, 14, 3.84f, 9, stone);
    if (night) emission(warmWhite(0.20f));
    box(0, 4.19f, 0, 14.46f, 0.25f, 9.5f, trim);
    if (night) emission({});
    box(0, 4.41f, 0, 14.25f, 0.14f, 9.22f, accent);
    box(0, 2.65f, 4.74f, 5.96f, 0.23f, 1.66f, trim);
    if (night) emission(warmWhite(0.68f));
    for (float side : {-1.0f, 1.0f}) {
        box(side * 1.62f, 2.52f, 5.03f, 0.52f, 0.052f, 0.16f, trim);
    }
    if (night) emission({});
    for (float side : {-1.0f, 1.0f}) {
        box(side * 2.65f, 1.38f, 5.31f, 0.32f, 2.42f, 0.32f, stone);
        box(side * 4.6f, 2.13f, 4.54f, 2.44f, 1.58f, 0.13f, trim);
        box(side * 4.6f, 2.13f, 4.63f, 2.18f, 1.3f, 0.06f, glass);
        box(side * 4.6f, 2.13f, 4.69f, 0.065f, 1.3f, 0.05f, accent);
        box(side * 4.15f, 2.03f, -4.54f, 2.33f, 1.37f, 0.14f, trim);
        box(side * 4.15f, 2.03f, -4.62f, 2.05f, 1.12f, 0.06f, glass);
        box(side * 7.03f, 2.16f, 0, 0.12f, 1.49f, 3.3f, trim);
        box(side * 7.12f, 2.16f, 0, 0.07f, 1.22f, 2.97f, glass);
    }
    box(0, 1.37f, 4.55f, 2.15f, 2.36f, 0.16f, metal);
    box(0, 0.13f, 4.93f, 5.83f, 0.26f, 1.49f, baseStone);
    box(0, 3.21f, 4.58f, 4.7f, 0.49f, 0.22f, accent);
    for (int i = -2; i <= 2; ++i) {
        const float height = museum ? 0.19f + 0.025f * (i * i) : 0.23f;
        box(i * 0.41f, 3.21f, 4.71f, 0.26f, height, 0.06f, trim);
    }
    if (!museum) {
        glPushMatrix();
        glTranslatef(0, 0.24f, 4.65f);
        serviceDoor();
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawCivicBuildings(bool night) {
    pavilion(-pavilionX, true, night);
    pavilion(pavilionX, false, night);
    glPushMatrix();
    glTranslatef(-17, 0, 35.5f);
    outdoorDisplay();
    glPopMatrix();
}

void addCivicColliders(citylab::Context& ctx) {
    for (float x : {-pavilionX, pavilionX}) {
        ctx.addCollider({x - 7, 0, pavilionZ - 4.5f}, {x + 7, 4.5f, pavilionZ + 4.57f});
    }
    ctx.addCollider({-18.25f, 0, 34.7f}, {-15.75f, 1.5f, 36.3f});
    ctx.addCollider({25, 0, 31.57f}, {26.1f, 2.55f, 32.45f});
}

}  // namespace team21
