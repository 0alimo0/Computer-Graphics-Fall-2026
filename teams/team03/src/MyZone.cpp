#include <citylab/CityLab.h>

#include "scene/Ground.h"
#include "scene/Landscaping.h"
#include "scene/Layout.h"

#include "buildings/MainLibrary.h"

#include <vector>

namespace team03 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        layout_ = createLayout(ctx.plot());

        ground_ = createGroundPlan(layout_);

        gardens_ = createLandscaping(layout_, ground_);

        mainLibrary_ = createMainLibrary(layout_.mainLibrary);

        registerMainLibraryColliders(ctx, mainLibrary_);

        ctx.log("Public library initialized");
    }

    void draw(const Context&) const override {
        drawGround(layout_, ground_);

        drawLandscaping(gardens_);

        drawMainLibrary(mainLibrary_);
    }

private:
    SceneLayout layout_{};

    GroundPlan ground_;

    std::vector<GardenBed> gardens_;

    MainLibraryModel mainLibrary_{};
};

}  // namespace team03

CITYLAB_REGISTER_ZONE(team03::MyZone);
