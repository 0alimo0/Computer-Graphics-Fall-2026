#include "CampusGeometry.h"
#include "Plot.h"

namespace team01 {
namespace {

using namespace mesh;

constexpr float theaterZ = -2.8f;
constexpr float shellRadius = 13.2f;
constexpr float domeSpring = 6.25f;
constexpr float domeRise = 10.5f;
constexpr float floorY = 0.12f;
constexpr float lobbyBack = 8.15f;
constexpr float lobbyFront = PlotLayout::planetariumHalfDepth;
constexpr float lobbyHalfWidth = 7.0f;
constexpr float lobbyRoof = 4.65f;
constexpr float doorHalfWidth = 2.15f;
constexpr ArcWall theaterWall{shellRadius, 12.77f, 0.275f, 0.0f, domeSpring, 36};

void domeVertex(float azimuth, float elevation, float radius, float rise, float sign) {
    const float x = std::sin(azimuth) * std::cos(elevation);
    const float y = std::sin(elevation);
    const float z = std::cos(azimuth) * std::cos(elevation);
    glNormal3f(sign * x / radius, sign * y / rise, sign * z / radius);
    glVertex3f(x * radius, domeSpring + y * rise, z * radius);
}

void drawDome() {
    constexpr int bays = 36;
    constexpr int bands = 8;
    glBegin(GL_QUADS);
    for (int bay = 0; bay < bays; ++bay) {
        const float a = 2.0f * pi * bay / bays;
        const float b = 2.0f * pi * (bay + 1) / bays;
        const float blue = bay % 3 == 0 ? 0.44f : 0.39f;
        for (int band = 0; band < bands; ++band) {
            const float low = (0.5f * pi) * band / bands;
            const float high = (0.5f * pi) * (band + 1) / bands;
            glColor3f(0.22f, 0.32f, blue);
            domeVertex(a, low, shellRadius, domeRise, 1.0f);
            domeVertex(b, low, shellRadius, domeRise, 1.0f);
            domeVertex(b, high, shellRadius, domeRise, 1.0f);
            domeVertex(a, high, shellRadius, domeRise, 1.0f);
            glColor3f(0.10f, 0.15f, 0.24f);
            domeVertex(b, low, 12.88f, domeRise - 0.30f, -1.0f);
            domeVertex(a, low, 12.88f, domeRise - 0.30f, -1.0f);
            domeVertex(a, high, 12.88f, domeRise - 0.30f, -1.0f);
            domeVertex(b, high, 12.88f, domeRise - 0.30f, -1.0f);
        }
        tint(navy);
        glNormal3f(0.0f, -1.0f, 0.0f);
        glVertex3f(shellRadius * std::sin(a), domeSpring, shellRadius * std::cos(a));
        glVertex3f(12.88f * std::sin(a), domeSpring, 12.88f * std::cos(a));
        glVertex3f(12.88f * std::sin(b), domeSpring, 12.88f * std::cos(b));
        glVertex3f(shellRadius * std::sin(b), domeSpring, shellRadius * std::cos(b));
    }
    glEnd();
}

void drawLobbyShell() {
    constexpr float middle = (lobbyFront + lobbyBack) * 0.5f;
    constexpr float depth = lobbyFront - lobbyBack;
    tint(limestone);
    box(0.0f, floorY * 0.5f, middle, 14.6f, floorY, depth);
    for (const float side : {-1.0f, 1.0f}) {
        box(side * lobbyHalfWidth, 2.28f, middle, 0.35f, 4.56f, depth);
        box(side * 4.65f, 2.28f, lobbyFront - 0.21f, 5.0f, 4.56f, 0.42f);
        tint(navy);
        box(side * 4.72f, 2.32f, lobbyFront + 0.015f, 3.25f, 2.12f, 0.06f);
        tint(teal);
        box(side * 4.72f, 2.32f, lobbyFront + 0.055f, 2.94f, 1.84f, 0.06f);
        tint(bronze);
        box(side * 4.72f, 2.32f, lobbyFront + 0.095f, 0.075f, 1.95f, 0.06f);
        tint(limestone);
    }
    tint(navy);
    box(0.0f, lobbyRoof, middle, 14.85f, 0.55f, depth + 0.5f);
    tint(bronze);
    box(0.0f, lobbyRoof + 0.07f, lobbyFront + 0.27f, 14.9f, 0.075f, 0.08f);
    tint(limestone);
    box(0.0f, 3.93f, lobbyFront - 0.20f, 4.3f, 1.25f, 0.42f);
}

}  // namespace

void drawPlanetarium() {
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, theaterZ);
    tint(navy);
    disk(0.0f, floorY, 0.0f, shellRadius, 48);
    tint(limestone);
    theaterWall.draw();
    tint(bronze);
    ring(13.18f, 13.28f, domeSpring - 0.09f);
    drawDome();
    glPopMatrix();
    drawLobbyShell();
}

void addPlanetariumColliders(citylab::Context& ctx, const PlotLayout& layout) {
    const float x = layout.planetariumX, z = layout.planetariumZ;
    theaterWall.addColliders(ctx, x, z + theaterZ);
    for (const float side : {-1.0f, 1.0f}) {
        collider(ctx, x + side * lobbyHalfWidth, z + (lobbyFront + lobbyBack) * 0.5f,
                 0.35f, lobbyFront - lobbyBack, 4.56f);
        collider(ctx, x + side * (doorHalfWidth + 2.50f), z + lobbyFront - 0.21f,
                 5.0f, 0.42f, 4.56f);
    }
}

}  // namespace team01
