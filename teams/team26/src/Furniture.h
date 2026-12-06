#pragma once

#include <citylab/CityLab.h>

namespace team26 {
const glm::vec3 kMetal{0.13f, 0.22f, 0.25f};
const glm::vec3 kTimber{0.65f, 0.39f, 0.19f};
const glm::vec3 kCream{0.95f, 0.91f, 0.74f};

inline void furnitureBox(const glm::vec3& center, const glm::vec3& size, const glm::vec3& color) {
    glColor3f(color.r, color.g, color.b);
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    glScalef(size.x, size.y, size.z);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

// Three local components: trunk and two foliage tiers.
inline void drawTree() {
    constexpr int kTreeSlices = 9;
    constexpr float kTrunkHeight = 1.8f;
    glColor3f(0.43f, 0.29f, 0.17f);
    citylab::shapes::cylinder(0.12f, kTrunkHeight, kTreeSlices);
    glPushMatrix();
    glTranslatef(0.0f, 1.3f, 0.0f);
    glColor3f(0.24f, 0.43f, 0.26f);
    citylab::shapes::cone(1.0f, 1.7f, kTreeSlices);
    glTranslatef(0.0f, 0.85f, 0.0f);
    glColor3f(0.34f, 0.53f, 0.29f);
    citylab::shapes::cone(0.72f, 1.3f, kTreeSlices);
    glPopMatrix();
}

// Four components; the arm points toward local +z.
inline void drawLamp() {
    furnitureBox({0.0f, 0.12f, 0.0f}, {0.45f, 0.24f, 0.45f}, kMetal);
    furnitureBox({0.0f, 1.9f, 0.0f}, {0.12f, 3.6f, 0.12f}, kMetal);
    furnitureBox({0.0f, 3.65f, 0.38f}, {0.14f, 0.14f, 0.88f}, kMetal);
    furnitureBox({0.0f, 3.56f, 0.74f}, {0.42f, 0.12f, 0.52f}, kCream);
}

// Eight components, sized for a seated person.
inline void drawBench() {
    constexpr float kSeatWidth = 2.4f;
    constexpr float kLegX = 0.85f;
    constexpr float kLegZ = 0.25f;
    for (float x : {-kLegX, kLegX}) {
        for (float z : {-kLegZ, kLegZ}) {
            furnitureBox({x, 0.25f, z}, {0.12f, 0.5f, 0.12f}, kMetal);
        }
    }
    furnitureBox({0.0f, 0.52f, 0.0f}, {kSeatWidth, 0.12f, 0.7f}, kTimber);
    for (float x : {-kLegX, kLegX}) {
        furnitureBox({x, 0.78f, -0.28f}, {0.12f, 0.52f, 0.12f}, kMetal);
    }
    furnitureBox({0.0f, 0.96f, -0.28f}, {kSeatWidth, 0.3f, 0.12f}, kTimber);
}

inline void drawFencePost() {
    furnitureBox({0.0f, 0.1f, 0.0f}, {0.34f, 0.2f, 0.34f}, kMetal);
    furnitureBox({0.0f, 0.82f, 0.0f}, {0.12f, 1.44f, 0.12f}, kMetal);
    furnitureBox({0.0f, 1.58f, 0.0f}, {0.18f, 0.12f, 0.18f}, kCream);
}

// Five components: stone rim, soil, and three low-poly flowering shrubs.
inline void drawMeadowBed() {
    furnitureBox({0.0f, 0.09f, 0.0f}, {2.6f, 0.18f, 1.5f}, {0.65f, 0.68f, 0.59f});
    furnitureBox({0.0f, 0.16f, 0.0f}, {2.4f, 0.10f, 1.3f}, {0.32f, 0.29f, 0.19f});
    for (float x : {-0.7f, 0.0f, 0.7f}) {
        glPushMatrix();
        glTranslatef(x, 0.45f, 0.0f);
        glScalef(0.85f, 0.60f, 0.9f);
        glColor3f(0.62f, 0.56f, 0.27f);
        citylab::shapes::sphere(0.5f, 8, 6);
        glPopMatrix();
    }
}
}  // namespace team26
