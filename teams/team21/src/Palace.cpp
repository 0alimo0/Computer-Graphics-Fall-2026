#include "Palace.h"
#include "Geometry.h"

#include <array>
#include <cmath>

namespace team21 {
namespace {

constexpr float pi = 3.14159265f;
constexpr float palaceZ = -13;
constexpr float facadeZ = 10.1f;
constexpr float clockHeight = 24.7f;

struct ProfilePoint {
    float x, y;
};

ProfilePoint archPoint(int segment, float radius, float spring) {
    constexpr int segments = 12;
    const float angle = pi * segment / segments;
    return {radius * std::cos(angle), spring + radius * std::sin(angle)};
}

void vertex(ProfilePoint point, float z) {
    glVertex3f(point.x, point.y, z);
}

// Extrude the curved upper trim. The two vertical jambs meet its end caps.
void archCap(float inner, float outer, float spring, float depth) {
    constexpr int segments = 12;
    glBegin(GL_QUADS);
    for (int i = 0; i < segments; ++i) {
        const auto a = archPoint(i, inner, spring);
        const auto b = archPoint(i + 1, inner, spring);
        const auto c = archPoint(i + 1, outer, spring);
        const auto d = archPoint(i, outer, spring);

        glNormal3f(0, 0, 1);
        vertex(a, depth); vertex(d, depth); vertex(c, depth); vertex(b, depth);
        glNormal3f(0, 0, -1);
        vertex(b, 0); vertex(c, 0); vertex(d, 0); vertex(a, 0);

        const float middle = pi * (i + 0.5f) / segments;
        glNormal3f(std::cos(middle), std::sin(middle), 0);
        vertex(d, 0); vertex(c, 0); vertex(c, depth); vertex(d, depth);
        glNormal3f(-std::cos(middle), -std::sin(middle), 0);
        vertex(a, depth); vertex(b, depth); vertex(b, 0); vertex(a, 0);
    }
    glNormal3f(0, -1, 0);
    for (float side : {1.0f, -1.0f}) {
        const ProfilePoint left{side > 0 ? inner : -outer, spring};
        const ProfilePoint right{side > 0 ? outer : -inner, spring};
        vertex(left, 0); vertex(right, 0); vertex(right, depth); vertex(left, depth);
    }
    glEnd();
}

void archedOpening(bool doorway) {
    constexpr float spring = 1.65f;
    constexpr float inner = 0.53f;
    constexpr float outer = 0.67f;
    constexpr float depth = 0.16f;
    color(doorway ? metal : glass);
    glNormal3f(0, 0, 1);
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0, spring, 0.025f);
    for (int i = 0; i <= 12; ++i) vertex(archPoint(i, inner, spring), 0.025f);
    glEnd();
    box(0, spring / 2, 0.011f, 2 * inner, spring, 0.028f, doorway ? metal : glass);
    color(trim);
    archCap(inner, outer, spring, depth);
    for (float side : {-1.0f, 1.0f}) {
        box(side * (inner + outer) / 2, spring / 2, depth / 2,
            outer - inner, spring, depth, trim);
    }
    box(0, 0, 0.12f, 1.52f, 0.14f, 0.34f, trim);
    box(0, spring / 2 + 0.16f, 0.035f, 0.05f, spring + 0.32f, 0.04f, baseStone);
    if (!doorway) {
        box(0, spring - 0.08f, 0.036f, 1.06f, 0.045f, 0.04f, baseStone);
    }
}

void opening(float x, float y, float z, float yaw, float width, float height, bool doorway = false) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(yaw, 0, 1, 0);
    glScalef(width, height, 1);
    archedOpening(doorway);
    glPopMatrix();
}

void pilaster() {
    box(0, 0.24f, 0, 0.75f, 0.48f, 0.48f, baseStone);
    box(0, 1.73f, 0, 0.46f, 2.5f, 0.34f, stone);
    box(0, 3.04f, 0, 0.7f, 0.20f, 0.50f, trim);
}

void wing(float side) {
    constexpr float width = 21;
    glPushMatrix();
    glTranslatef(side * 16.5f, 0, -1.2f);
    box(0, 5.25f, 0, width, 10.5f, 20, stone);
    box(0, 0.55f, 0, width + 0.25f, 1.1f, 20.25f, baseStone);
    for (float y : {3.8f, 7.15f, 10.45f}) {
        box(0, y, 0, width + 0.34f, 0.17f, 20.34f, trim);
    }
    box(0, 10.70f, 0, width + 0.65f, 0.38f, 20.65f, baseStone);
    glPushMatrix();
    glTranslatef(0, 10.89f, 0);
    glRotatef(90, 0, 1, 0);
    color(roof);
    citylab::shapes::gableRoof(20.3f, 1.65f, width + 0.40f);
    glPopMatrix();

    for (int bay = -2; bay <= 2; ++bay) {
        const float x = 3.72f * bay;
        const float scale = bay == 0 ? 1.14f : 1.0f;
        for (float y : {1.23f, 4.12f, 7.48f}) {
            opening(x, y, 10.025f, 0, scale, 0.91f);
            opening(x, y, -10.025f, 180, scale, 0.91f);
        }
    }
    for (float z : {-6.1f, 0.0f, 6.1f}) {
        for (float y : {1.23f, 4.12f, 7.48f}) {
            opening(side * 10.525f, y, z, side * 90, 1.0f, 0.91f);
        }
    }
    for (int post = 0; post <= 5; ++post) {
        glPushMatrix();
        glTranslatef(-9.45f + 3.78f * post, 7.25f, 10.025f);
        glScalef(post % 5 == 0 ? 1.22f : 1.0f, 1.0f, 1.0f);
        pilaster();
        glPopMatrix();
    }
    glPopMatrix();
}

void clockFace() {
    glPushMatrix();
    glRotatef(90, 1, 0, 0);
    color(baseStone);
    citylab::shapes::torus(2.07f, 0.12f, 32, 8);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0, 0, 0.03f);
    glRotatef(90, 1, 0, 0);
    color({0.91f, 0.86f, 0.73f});
    citylab::shapes::disk(2.02f, 48);
    glPopMatrix();

    for (int tick = 0; tick < 12; ++tick) {
        glPushMatrix();
        glRotatef(-30.0f * tick, 0, 0, 1);
        const bool quarter = tick % 3 == 0;
        box(0, 1.73f, 0.065f, quarter ? 0.14f : 0.075f, quarter ? 0.39f : 0.24f, 0.055f, metal);
        glPopMatrix();
    }
    // Both hands show 10:10 on each face.
    glPushMatrix();
    glRotatef(55, 0, 0, 1);
    box(0, 0.48f, 0.10f, 0.15f, 1.16f, 0.075f, metal);
    glPopMatrix();
    glPushMatrix();
    glRotatef(-60, 0, 0, 1);
    box(0, 0.68f, 0.14f, 0.10f, 1.58f, 0.06f, metal);
    glPopMatrix();
    box(0, 0, 0.17f, 0.24f, 0.24f, 0.12f, metal);
}

// Closed, chamfered frustum for the tower cap. Profile goes clockwise from above.
void crownCap() {
    constexpr std::array<glm::vec2, 8> outline{{
        {-3.65f, 2.82f}, {-2.82f, 3.65f}, {2.82f, 3.65f}, {3.65f, 2.82f},
        {3.65f, -2.82f}, {2.82f, -3.65f}, {-2.82f, -3.65f}, {-3.65f, -2.82f},
    }};
    constexpr float lower = 28.95f, upper = 29.65f, taper = 0.88f;
    color(baseStone);
    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < outline.size(); ++i) {
        const auto a = outline[i];
        const auto b = outline[(i + 1) % outline.size()];
        const auto normal = glm::normalize(glm::vec2(a.y - b.y, b.x - a.x));
        glNormal3f(normal.x, 0.4f, normal.y);
        glVertex3f(a.x, lower, a.y); glVertex3f(b.x, lower, b.y);
        glVertex3f(b.x * taper, upper, b.y * taper); glVertex3f(a.x * taper, upper, a.y * taper);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, upper, 0);
    for (std::size_t i = 0; i <= outline.size(); ++i) {
        const auto p = outline[i % outline.size()] * taper;
        glVertex3f(p.x, upper, p.y);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, -1, 0);
    glVertex3f(0, lower, 0);
    for (std::size_t i = outline.size(); ; --i) {
        const auto p = outline[i % outline.size()];
        glVertex3f(p.x, lower, p.y);
        if (i == 0) break;
    }
    glEnd();
}

void tower() {
    glPushMatrix();
    glTranslatef(0, 0, 2.25f);
    box(0, 14.0f, 0, 6.8f, 28, 6.8f, stone);
    box(0, 20.4f, 0, 7.0f, 0.22f, 7.0f, trim);
    box(0, 27.1f, 0, 7.02f, 0.26f, 7.02f, trim);
    box(0, 28.0f, 0, 7.34f, 0.28f, 7.34f, trim);
    box(0, 28.55f, 0, 6.76f, 0.84f, 6.76f, baseStone);
    crownCap();
    box(0, 30.0f, 0, 6.1f, 0.7f, 6.1f, trim);
    box(0, 31.7f, 0, 0.075f, 2.75f, 0.075f, metal);
    box(0.52f, 32.77f, 0, 1.02f, 0.18f, 0.035f, {0.19f, 0.48f, 0.29f});
    box(0.52f, 32.59f, 0, 1.02f, 0.18f, 0.035f, trim);
    box(0.52f, 32.41f, 0, 1.02f, 0.18f, 0.035f, {0.67f, 0.19f, 0.18f});

    for (int side = 0; side < 4; ++side) {
        glPushMatrix();
        glRotatef(90.0f * side, 0, 1, 0);
        for (float x : {-2.85f, 2.85f}) {
            box(x, 20.36f, 3.45f, 0.49f, 14.75f, 0.18f, trim);
            box(x, 28.7f, 3.0f, 0.59f, 1.25f, 0.59f, trim);
        }
        opening(-0.88f, 15.3f, 3.43f, 0, 0.93f, 1.52f);
        opening(0.88f, 15.3f, 3.43f, 0, 0.93f, 1.52f);
        glTranslatef(0, clockHeight, 3.52f);
        clockFace();
        glPopMatrix();
    }
    glPopMatrix();
}

}  // namespace

void drawPalace() {
    glPushMatrix();
    glTranslatef(0, 0, palaceZ);
    wing(-1);
    wing(1);
    box(0, 6.65f, 0, 12, 13.3f, 20.2f, stone);
    box(0, 0.55f, 0, 12.35f, 1.1f, 20.43f, baseStone);
    box(0, 13.29f, 0, 12.44f, 0.32f, 20.55f, trim);
    box(0, 12.23f, facadeZ, 12.16f, 0.22f, 0.54f, trim);
    for (float side : {-1.0f, 1.0f}) {
        box(side * 4.92f, 6.15f, facadeZ, 0.76f, 12.3f, 0.64f, trim);
        opening(side * 3.34f, 1.18f, facadeZ + 0.03f, 0, 1.03f, 1.12f);
        opening(side * 3.05f, 7.8f, facadeZ + 0.03f, 0, 1.07f, 1.45f);
        opening(side * 1.40f, 7.8f, facadeZ + 0.03f, 0, 1.07f, 1.45f);
        opening(side * 2.8f, 7.8f, -facadeZ - 0.03f, 180, 1.14f, 1.2f);
    }
    for (int step = 0; step < 4; ++step) {
        const float y = 0.15f * (step + 1);
        box(0, y / 2, 11.03f - 0.20f * step, 6.55f - 0.23f * step, y,
            1.9f - 0.40f * step, step % 2 == 0 ? baseStone : stone);
    }
    opening(0, 0.63f, facadeZ + 0.03f, 0, 2.65f, 2.65f, true);
    box(0, 6.93f, facadeZ, 8.0f, 0.22f, 0.82f, trim);
    tower();
    glPopMatrix();
}

void addPalaceColliders(citylab::Context& ctx) {
    ctx.addCollider({-27, 0, palaceZ - 11.2f}, {-6, 12.5f, palaceZ + 8.8f});
    ctx.addCollider({6, 0, palaceZ - 11.2f}, {27, 12.5f, palaceZ + 8.8f});
    ctx.addCollider({-6, 0, palaceZ - facadeZ}, {6, 30.35f, palaceZ + facadeZ});
}

}  // namespace team21
