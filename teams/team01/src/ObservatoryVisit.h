#pragma once

#include "CampusGeometry.h"
#include "Plot.h"

#include <array>

namespace team01::observatory {

inline constexpr std::array<float, 4> levels{0.10f, 5.80f, 11.50f, PlotLayout::observatoryRoofY};
inline constexpr float innerRadius = PlotLayout::observatoryRadius - .98f;
inline constexpr float exteriorRadius = PlotLayout::observatoryRadius - .25f;

inline mesh::ArcWall wallSpan(float from, float to, float inner, float outer,
                              float bottom, float top, int segments) {
    return {outer, inner, mesh::pi - (to - from) * 0.5f, bottom, top,
            segments, (from + to) * 0.5f - mesh::pi};
}

void drawAccessStructure();
void addAccessColliders(citylab::Context& ctx, const PlotLayout& layout);

class Visit {
public:
    ~Visit();
    void init(citylab::Context& ctx);
    void update(const citylab::Frame& frame, const PlotLayout& layout);
    void draw() const;
    void toggleView();
    void toggleSpectrum();
    void reset() { selected_ = -1; spectrumOn_ = true; }
    bool galleryVisible() const;

private:
    void drawLevel(int level) const;
    void drawRoof() const;

    std::array<GLuint, 8> exhibitions_{};
    GLuint signage_ = 0;
    GLuint views_ = 0;
    GLuint rooms_ = 0;
    glm::vec3 eye_{};
    int selected_ = -1;
    bool spectrumOn_ = true;
};

}  // namespace team01::observatory
