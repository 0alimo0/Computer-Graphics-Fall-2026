#pragma once

#include <citylab/CityLab.h>

namespace team21 {

struct Color {
    float red, green, blue;
};

inline constexpr Color stone{0.72f, 0.66f, 0.56f};
inline constexpr Color trim{0.86f, 0.80f, 0.69f};
inline constexpr Color baseStone{0.52f, 0.49f, 0.43f};
inline constexpr Color roof{0.28f, 0.28f, 0.25f};
inline constexpr Color metal{0.16f, 0.20f, 0.19f};
inline constexpr Color glass{0.15f, 0.23f, 0.25f};

constexpr Color warmWhite(float intensity) {
    return {intensity, 0.91f * intensity, 0.77f * intensity};
}

inline void color(Color value) {
    glColor3f(value.red, value.green, value.blue);
}

inline void emission(Color value) {
    const GLfloat rgba[] = {value.red, value.green, value.blue, 1.0f};
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, rgba);
}

enum class Accent : GLubyte {
    off, stone, clockBrow, dial, lens, entranceLens, pavilionWall, pavilionTrim, water, ground, count
};

struct Appearance {
    bool useLists;
    bool night;
};

constexpr float accentStrength(Accent accent) {
    constexpr float strengths[] = {0, 0.23f, 0.39f, 0.60f, 0.69f, 0.57f, 0.10f, 0.20f, 0.09f};
    return strengths[static_cast<GLubyte>(accent)];
}

inline void callAppearance(Accent accent) {
    const auto offset = static_cast<GLubyte>(accent);
    glCallLists(1, GL_UNSIGNED_BYTE, &offset);
}

inline void glow(const Appearance& appearance, Accent accent) {
    if (appearance.useLists) callAppearance(accent);
    else if (appearance.night) emission(warmWhite(accentStrength(accent)));
}

inline void box(float x, float y, float z, float w, float h, float d, Color finish) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(w, h, d);
    color(finish);
    citylab::shapes::box(1.0f, 1.0f, 1.0f);
    glPopMatrix();
}

inline void rectangle(float x, float y, float z, float width, float depth, Color finish) {
    glPushMatrix();
    glTranslatef(x, y, z);
    color(finish);
    citylab::shapes::plane(width, depth);
    glPopMatrix();
}

}  // namespace team21
