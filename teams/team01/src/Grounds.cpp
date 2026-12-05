#include "CampusGeometry.h"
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

}  // namespace

void drawCampusGrounds(const PlotLayout& layout) {
    drawMeridianPavilion(layout.pavilionZ);
}

void addCampusColliders(Context& ctx, const PlotLayout& layout) {
    for (const float x : {-pavilionColumnX, pavilionColumnX}) {
        for (const float z : {-pavilionColumnZ, 0.0f, pavilionColumnZ}) {
            collider(ctx, x, layout.pavilionZ + z, 0.66f, 0.66f, 4.45f);
        }
    }
}

}  // namespace team01
