#include <citylab/CityLab.h>

#include "scene/Ground.h"
#include "scene/Landscaping.h"
#include "scene/Layout.h"

#include "buildings/ChildrenLibrary.h"
#include "buildings/MainLibrary.h"
#include "buildings/ReadingPavilion.h"

#include <vector>

namespace team03 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        layout_ = createLayout(ctx.plot());

        ground_ = createGroundPlan(layout_);

        gardens_ = createLandscaping(layout_, ground_);

        // Create the main library.
        mainLibrary_ = createMainLibrary(layout_.mainLibrary);

        // Create the reading pavilion.
        readingPavilion_ = createReadingPavilion(layout_.readingPavilion);

        // Create the children's library.
        childrenLibrary_ = createChildrenLibrary(layout_.childrenLibrary);

        // Register building colliders.
        registerMainLibraryColliders(ctx, mainLibrary_);

        buildingParts::registerColliders(ctx, readingPavilion_);

        buildingParts::registerColliders(ctx, childrenLibrary_);

        ctx.log("Public library initialized");
    }

    void draw(const Context&) const override {
        drawGround(layout_, ground_);

        drawLandscaping(gardens_);

        drawMainLibrary(mainLibrary_);

        buildingParts::draw(readingPavilion_);

        buildingParts::draw(childrenLibrary_);
    }

private:
    SceneLayout layout_{};

    GroundPlan ground_;

    std::vector<GardenBed> gardens_;

    MainLibraryModel mainLibrary_{};

    SecondaryBuildingModel readingPavilion_{};

    SecondaryBuildingModel childrenLibrary_{};
};

}  // namespace team03

CITYLAB_REGISTER_ZONE(team03::MyZone);
