#include "Geometry.h"
#include "CivicBuildings.h"
#include "Palace.h"
#include "SquareGarden.h"

namespace team21 {
namespace {

constexpr Color lawn{0.34f, 0.43f, 0.26f};
constexpr Color paving{0.65f, 0.61f, 0.54f};
constexpr Color edge{0.48f, 0.46f, 0.41f};

void drawSquare(const citylab::PlotInfo& plot) {
    const float halfWidth = plot.width / 2.0f;
    const float halfDepth = plot.depth / 2.0f;
    rectangle(0, 0, 0, plot.width, plot.depth, lawn);
    rectangle(0, 0.016f, halfDepth / 2, 8, halfDepth, paving);
    rectangle(0, 0.012f, 14, 53, 26, paving);
    rectangle(0, 0.013f, 37, 64, 5.5f, paving);
    rectangle(0, 0.012f, -23, plot.width - 30, 7, paving);
    for (float side : {-1.0f, 1.0f}) {
        rectangle(side * 4.3f, 0.024f, halfDepth / 2 + 13.5f, 0.4f, halfDepth - 27, edge);
        rectangle(side * (halfWidth - 4), 0.014f, 0, 3.2f, plot.depth - 14, paving);
        rectangle(side * (halfWidth - 14), 0.013f, -23, 18, 3.2f, paving);
        rectangle(side * (halfWidth - 15), 0.013f, 14, 21, 3.2f, paving);
        rectangle(side * 15, 0.013f, -37, 3.2f, 28, paving);
    }
    rectangle(0, 0.012f, -44, plot.width - 14, 3.2f, paving);
}

}  // namespace

class CivicSquareZone : public citylab::Zone {
public:
    void init(citylab::Context& ctx) override {
        addPalaceColliders(ctx);
        addCivicColliders(ctx);
        addGardenColliders(ctx);
    }

    void draw(const citylab::Context& ctx) const override {
        drawSquare(ctx.plot());
        drawPalace();
        drawCivicBuildings();
        drawSquareGarden();
    }
};

}  // namespace team21

CITYLAB_REGISTER_ZONE(team21::CivicSquareZone);
