#include "Plot.h"

#include <optional>

namespace team01 {
class ObservatoryZone : public citylab::Zone {
public:
    void init(citylab::Context& ctx) override {
        const auto& layout = layout_.emplace(ctx.plot());
        addSiteColliders(ctx, layout);
        addCampusColliders(ctx, layout);
        addObservatoryColliders(ctx, layout);
        addPlanetariumColliders(ctx, layout);
    }

    void draw(const citylab::Context&) const override {
        const auto& layout = *layout_;
        drawSite(layout);
        drawCampusGrounds(layout);

        glPushMatrix();
        glTranslatef(layout.observatoryX, 0.0f, layout.observatoryZ);
        drawObservatory();
        glPopMatrix();

        glPushMatrix();
        glTranslatef(layout.planetariumX, 0.0f, layout.planetariumZ);
        drawPlanetarium(transformDemo_);
        glPopMatrix();
    }

    void onKey(int key) override {
        if (key == 'm') transformDemo_.showVertex = !transformDemo_.showVertex;
        if (key == 'o') transformDemo_.swappedOrder = !transformDemo_.swappedOrder;
    }

    void reset() override { transformDemo_ = {}; }

private:
    TransformDemo transformDemo_;
    std::optional<PlotLayout> layout_;
};

}  // namespace team01

CITYLAB_REGISTER_ZONE(team01::ObservatoryZone);
