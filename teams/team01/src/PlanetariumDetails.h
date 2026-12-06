#pragma once
#include "CampusGeometry.h"

namespace team01::planetarium_detail {
using namespace mesh;

// All dimensions are local to the theater or lobby, not to the city.
constexpr float projectorZ = -8.95f;
constexpr float stageHeight = 0.36f;

// The optical head is a child of the pedestal; its lenses inherit its tilt.
inline void drawLens() {
    tint(bronze);
    citylab::shapes::cylinder(0.20f, 0.22f, 10);
    glTranslatef(0.0f, 0.22f, 0.0f);
    tint(navy);
    citylab::shapes::cylinder(0.16f, 0.10f, 10);
    glTranslatef(0.0f, 0.101f, 0.0f);
    glColor3f(0.34f, 0.67f, 0.81f);
    citylab::shapes::disk(0.13f, 10);
}

inline void drawProjector() {
    glPushMatrix();
    glTranslatef(0.0f, stageHeight, projectorZ);
    tint(limestone);
    citylab::shapes::cylinder(0.64f, 0.13f, 20);
    tint(navy);
    box(0.0f, 0.45f, 0.0f, 0.68f, 0.64f, 0.55f);
    tint(bronze);
    box(0.0f, 0.78f, 0.0f, 0.90f, 0.10f, 0.74f);
    glPushMatrix();
    glTranslatef(0.0f, 1.24f, 0.0f);
    glRotatef(12.0f, 1.0f, 0.0f, 0.0f);
    tint(navy);
    citylab::shapes::sphere(0.48f, 12, 8);
    for (int i = 0; i < 6; ++i) {
        glPushMatrix();
        glRotatef(60.0f * i, 0.0f, 1.0f, 0.0f);
        glRotatef(65.0f, 1.0f, 0.0f, 0.0f);
        glTranslatef(0.0f, 0.39f, 0.0f);
        drawLens();
        glPopMatrix();
    }
    glPushMatrix();
    glTranslatef(0.0f, 0.42f, 0.0f);
    drawLens();
    glPopMatrix();
    glPopMatrix();
    glPopMatrix();
}

// Letter outlines made from reusable flat strokes. No font textures.
struct Stroke { float x1, y1, x2, y2; };
inline void letterStroke(Stroke s, float width) {
    const float dx = s.x2 - s.x1, dy = s.y2 - s.y1;
    const float k = width * 0.5f / std::hypot(dx, dy);
    const float nx = -dy * k, ny = dx * k;
    glBegin(GL_QUADS);
    glNormal3f(0.0f, 0.0f, 1.0f);
    glVertex3f(s.x1 - nx, s.y1 - ny, 0.0f);
    glVertex3f(s.x2 - nx, s.y2 - ny, 0.0f);
    glVertex3f(s.x2 + nx, s.y2 + ny, 0.0f);
    glVertex3f(s.x1 + nx, s.y1 + ny, 0.0f);
    glEnd();
}
inline void drawLetter(char ch) {
    const auto line = [](float x1, float y1, float x2, float y2) {
        letterStroke({x1, y1, x2, y2}, 0.09f);
    };
    switch (ch) {
    case 'P': line(0,0,0,1); line(0,1,0.65f,1); line(0.65f,1,0.65f,0.52f); line(0.65f,0.52f,0,0.52f); break;
    case 'L': line(0,1,0,0); line(0,0,0.65f,0); break;
    case 'A': line(0,0,0.325f,1); line(0.325f,1,0.65f,0); line(0.15f,0.45f,0.50f,0.45f); break;
    case 'N': line(0,0,0,1); line(0,1,0.65f,0); line(0.65f,0,0.65f,1); break;
    case 'E': line(0,0,0,1); line(0,1,0.65f,1); line(0,0.5f,0.55f,0.5f); line(0,0,0.65f,0); break;
    case 'T': line(0,1,0.65f,1); line(0.325f,1,0.325f,0); break;
    case 'R': line(0,0,0,1); line(0,1,0.65f,1); line(0.65f,1,0.65f,0.52f); line(0.65f,0.52f,0,0.52f); line(0.3f,0.52f,0.65f,0); break;
    case 'I': line(0,1,0.65f,1); line(0.325f,1,0.325f,0); line(0,0,0.65f,0); break;
    case 'U': line(0,1,0,0); line(0,0,0.65f,0); line(0.65f,0,0.65f,1); break;
    case 'M': line(0,0,0,1); line(0,1,0.325f,0.50f); line(0.325f,0.50f,0.65f,1); line(0.65f,1,0.65f,0); break;
    }
}

inline void drawEntranceSign(float front) {
    constexpr char name[] = "PLANETARIUM";
    constexpr int letters = sizeof(name) - 1;
    constexpr float scale = 0.36f, advance = 0.91f;
    tint(navy);
    box(0.0f, 3.95f, front + 0.055f, 4.12f, 0.72f, 0.10f);
    tint(bronze);
    box(0.0f, 3.64f, front + 0.117f, 4.03f, 0.04f, 0.025f);
    glPushMatrix();
    glTranslatef(-scale * ((letters - 1) * advance + 0.65f) * 0.5f,
                 3.77f, front + 0.12f);
    glScalef(scale, scale, scale);
    tint(limestone);
    for (int i = 0; i < letters; ++i) {
        glPushMatrix();
        glTranslatef(i * advance, 0.0f, 0.0f);
        drawLetter(name[i]);
        glPopMatrix();
    }
    glPopMatrix();
}

// Small orbital model on the existing lobby exhibit counter.
inline void drawOrbitExhibit() {
    glPushMatrix();
    glTranslatef(4.65f, 1.38f, 12.02f);
    tint(bronze);
    citylab::shapes::cylinder(0.26f, 0.12f, 16);
    tint(navy);
    citylab::shapes::cylinder(0.055f, 0.48f, 10);
    glTranslatef(0.0f, 0.54f, 0.0f);
    glColor3f(0.94f, 0.63f, 0.24f);
    citylab::shapes::sphere(0.18f, 10, 6);
    for (int i = 0; i < 3; ++i) {
        glPushMatrix();
        glRotatef(18.0f + i * 19.0f, 1.0f, 0.0f, 0.0f);
        glRotatef(45.0f + i * 115.0f, 0.0f, 1.0f, 0.0f);
        const float radius = 0.30f + 0.12f * i;
        tint(bronze);
        citylab::shapes::torus(radius, 0.012f, 16, 4);
        glTranslatef(radius, 0.0f, 0.0f);
        tint(i == 1 ? teal : limestone);
        citylab::shapes::sphere(0.065f + i * 0.012f, 8, 5);
        glPopMatrix();
    }
    glPopMatrix();
}

// Wall-mounted acoustic panels, away from the theater's access opening.
inline void drawAcousticPanel() {
    tint(navy);
    box(0.0f, 0.0f, 0.0f, 1.16f, 2.45f, 0.11f);
    tint(bronze);
    for (int i = 0; i < 3; ++i)
        box(-0.42f + 0.42f * i, 0.0f, -0.07f, 0.075f, 2.28f, 0.08f);
}

inline void drawAcousticRing() {
    for (int i = 1; i < 12; ++i) {
        glPushMatrix();
        glRotatef(i * 30.0f, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 3.0f, 12.60f);
        glScalef(1.0f, (i % 2 == 0 ? 1.05f : 0.95f), 1.0f);
        drawAcousticPanel();
        glPopMatrix();
    }
}
} // namespace team01::planetarium_detail
