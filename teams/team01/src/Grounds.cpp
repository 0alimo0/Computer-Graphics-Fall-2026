#include "CampusGeometry.h"
#include "Constellations.h"
#include "Plot.h"

namespace team01 {
namespace {

using namespace mesh;
using namespace citylab;

constexpr float pavilionHalfDepth = 5.3f;
constexpr float pavilionFloor = 0.14f;
constexpr float pavilionColumnX = 4.65f;
constexpr float pavilionColumnZ = 3.75f;

void face(glm::vec3 a, glm::vec3 b, glm::vec3 c, glm::vec3 d) {
    const auto normal = glm::normalize(glm::cross(b - a, c - a));
    glNormal3f(normal.x, normal.y, normal.z);
    for (const auto p : {a, b, c, d}) glVertex3f(p.x, p.y, p.z);
}

void drawPavilionRoof() {
    // Folded roof profile, extruded along z with a closed soffit and fascia.
    constexpr glm::vec2 profile[] = {
        {-5.75f, 4.40f}, {-4.20f, 4.64f}, {-2.15f, 5.36f}, {0.0f, 6.78f},
        {2.15f, 5.36f}, {4.20f, 4.64f}, {5.75f, 4.40f},
    };
    constexpr float thickness = 0.23f;
    constexpr int bays = sizeof(profile) / sizeof(profile[0]) - 1;
    glBegin(GL_QUADS);
    for (int i = 0; i < bays; ++i) {
        const auto a = profile[i], b = profile[i + 1];
        const float z = pavilionHalfDepth;
        const glm::vec3 al{a.x, a.y, -z}, ar{a.x, a.y, z};
        const glm::vec3 bl{b.x, b.y, -z}, br{b.x, b.y, z};
        constexpr glm::vec3 down{0.0f, -thickness, 0.0f};
        tint(i % 2 == 0 ? navy : Color{0.22f, 0.33f, 0.40f});
        face(ar, br, bl, al);
        tint(limestone);
        face(al + down, bl + down, br + down, ar + down);
        tint(bronze);
        face(ar + down, br + down, br, ar);
        face(al, bl, bl + down, al + down);
        if (i == 0) face(al + down, ar + down, ar, al);
        if (i == bays - 1) face(br + down, bl + down, bl, br);
    }
    glEnd();
}

void drawMeridianPavilion(float z) {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, z);
    tint(limestone);
    box(0.0f, pavilionFloor * 0.5f, 0.0f, 11.6f, pavilionFloor, 10.85f);
    tint(navy);
    box(0.0f, 0.142f, 0.0f, 10.90f, 0.022f, 9.95f);
    tint(bronze);
    stroke(0.0f, -4.85f, 0.0f, 4.85f, 0.157f, 0.11f);
    for (int i = -4; i <= 4; ++i) {
        const float halfLength = i % 2 == 0 ? 0.57f : 0.34f;
        stroke(-halfLength, static_cast<float>(i), halfLength, static_cast<float>(i), 0.159f, 0.048f);
    }
    for (const float x : {-pavilionColumnX, pavilionColumnX}) {
        for (const float pz : {-pavilionColumnZ, 0.0f, pavilionColumnZ}) {
            tint(limestone);
            box(x, 0.37f, pz, 0.66f, 0.46f, 0.66f);
            tint(navy);
            box(x, 2.45f, pz, 0.33f, 3.77f, 0.33f);
            tint(bronze);
            box(x, 4.25f, pz, 0.54f, 0.13f, 0.54f);
        }
        tint(navy);
        box(x, 4.35f, 0.0f, 0.26f, 0.26f, 9.85f);
    }
    drawPavilionRoof();
    glPopMatrix();
}

constexpr float viewingPadRadius = 3.52f;

void drawViewingTelescope(float x, float z, float yaw) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    glRotatef(yaw, 0.0f, 1.0f, 0.0f);
    tint(limestone);
    shapes::cylinder(viewingPadRadius, 0.12f, 30);
    tint(navy);
    disk(0.0f, 0.126f, 0.0f, 3.23f, 30);
    tint(bronze);
    ring(2.84f, 2.91f, 0.13f, 30);
    glTranslatef(0.0f, 0.12f, 0.0f);
    tint(limestone);
    shapes::cylinder(0.54f, 0.19f, 16);
    tint(navy);
    shapes::cylinder(0.19f, 1.49f, 12);
    for (const float side : {-1.0f, 1.0f}) {
        box(side * 0.28f, 1.43f, 0.0f, 0.16f, 0.54f, 0.24f);
    }

    glTranslatef(0.0f, 1.64f, 0.0f);
    glRotatef(54.0f, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -0.75f, 0.0f);
    tint(limestone);
    shapes::cylinder(0.215f, 1.62f, 16);
    glTranslatef(0.0f, 1.55f, 0.0f);
    tint(bronze);
    shapes::cylinder(0.27f, 0.20f, 16);
    glTranslatef(0.0f, 0.201f, 0.0f);
    tint(teal);
    shapes::disk(0.20f, 16);
    glPopMatrix();
}

void drawSundial(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    tint(limestone);
    shapes::cylinder(3.12f, 0.14f, 36);
    tint(navy);
    ring(2.65f, 2.94f, 0.145f);
    tint(limestone);
    disk(0.0f, 0.15f, 0.0f, 2.60f);
    tint(bronze);
    ring(2.53f, 2.58f, 0.154f);
    constexpr float sinLatitude = 0.58f;
    for (int hour = -6; hour <= 6; ++hour) {
        const float angle = pi * hour / 12.0f;
        const float markAngle = std::atan2(sinLatitude * std::sin(angle), std::cos(angle));
        const float dx = std::sin(markAngle), dz = -std::cos(markAngle);
        stroke(dx * 1.95f, dz * 1.95f, dx * 2.45f, dz * 2.45f, 0.160f, 0.066f);
    }

    // Solid bronze gnomon. The upper edge rises along the marked meridian.
    constexpr float w = 0.11f;
    constexpr glm::vec3 a{-w, 0.16f, -1.32f}, b{-w, 0.16f, 1.21f}, c{-w, 1.91f, -1.32f};
    constexpr glm::vec3 right{2.0f * w, 0.0f, 0.0f};
    glBegin(GL_QUADS);
    face(a, c, c + right, a + right);
    face(b, b + right, c + right, c);
    face(a, a + right, b + right, b);
    glEnd();
    glBegin(GL_TRIANGLES);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    for (const auto v : {a, b, c}) glVertex3f(v.x, v.y, v.z);
    glNormal3f(1.0f, 0.0f, 0.0f);
    for (const auto v : {c + right, b + right, a + right}) glVertex3f(v.x, v.y, v.z);
    glEnd();
    glPopMatrix();
}

constexpr glm::vec2 mapGroups[] = {{-1.70f, -1.60f}, {1.70f, -1.45f},
                                    {-1.72f, 1.65f}, {1.65f, 1.62f}};

void drawSkyCourt(float x, float z) {
    glPushMatrix();
    glTranslatef(x, 0.0f, z);
    tint(limestone);
    box(0.0f, 0.055f, 0.0f, 2.0f * PlotLayout::courtHalfWidth,
        0.11f, 2.0f * PlotLayout::courtHalfDepth);
    tint(navy);
    disk(0.0f, 0.124f, 0.0f, 4.55f, 48);
    tint(bronze);
    ring(4.27f, 4.36f, 0.129f, 48);
    ring(3.75f, 3.79f, 0.130f, 48);
    for (int tick = 0; tick < 24; ++tick) {
        const float angle = pi * tick / 12.0f;
        const float dx = std::sin(angle), dz = std::cos(angle);
        const float inner = tick % 6 == 0 ? 3.95f : 4.08f;
        stroke(dx * inner, dz * inner, dx * 4.24f, dz * 4.24f,
               0.135f, tick % 6 == 0 ? 0.08f : 0.042f);
    }
    for (std::size_t group = 0; group < constellations.size(); ++group) {
        const auto& pattern = constellations[group];
        const auto position = [&](int star) { return mapGroups[group] + 1.14f * pattern.stars[star]; };
        tint(teal);
        for (int i = 0; i < pattern.linkCount; ++i) {
            const auto a = position(pattern.links[i].x);
            const auto b = position(pattern.links[i].y);
            stroke(a.x, a.y, b.x, b.y, 0.137f, 0.051f);
        }
        tint(limestone);
        for (int i = 0; i < pattern.count; ++i) {
            const auto star = position(i);
            disk(star.x, 0.144f, star.y, i % 3 == 0 ? 0.11f : 0.075f, 8);
        }
    }
    tint(bronze);
    disk(0.0f, 0.14f, 0.0f, 0.12f, 10);
    glPopMatrix();
}

}  // namespace

void drawCampusGrounds(const PlotLayout& layout) {
    drawMeridianPavilion(layout.pavilionZ);
    drawSundial(layout.sundialX, layout.sundialZ);
    drawSkyCourt(layout.courtX, layout.courtZ);
    drawViewingTelescope(layout.observatoryX - 7.1f, layout.pavilionZ, -30.0f);
    drawViewingTelescope(layout.observatoryX + 4.5f, layout.pavilionZ, 28.0f);
}

void addCampusColliders(Context& ctx, const PlotLayout& layout) {
    collider(ctx, layout.sundialX, layout.sundialZ - 0.055f, 0.24f, 2.53f, 1.91f);
    collider(ctx, layout.observatoryX - 7.1f, layout.pavilionZ, 1.28f, 1.40f, 2.50f);
    collider(ctx, layout.observatoryX + 4.5f, layout.pavilionZ, 1.28f, 1.40f, 2.50f);
    for (const float x : {-pavilionColumnX, pavilionColumnX}) {
        for (const float z : {-pavilionColumnZ, 0.0f, pavilionColumnZ}) {
            collider(ctx, x, layout.pavilionZ + z, 0.66f, 0.66f, 4.45f);
        }
    }
}

}  // namespace team01
