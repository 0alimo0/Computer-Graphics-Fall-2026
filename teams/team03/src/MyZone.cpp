#include <citylab/CityLab.h>

#include "scene/Ground.h"
#include "scene/Landscaping.h"
#include "scene/Layout.h"

#include "buildings/ChildrenExterior.h"
#include "buildings/ChildrenLibrary.h"
#include "buildings/LibraryRoof.h"
#include "buildings/MainLibrary.h"
#include "buildings/ReadingPavilion.h"

#include "objects/BonusGeometry.h"
#include "objects/HingedParts.h"
#include "objects/Landmark.h"

#include <stdexcept>
#include <vector>

namespace team03 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        // Create the scene layout.
        layout_ = createLayout(ctx.plot());

        // Create ground and pedestrian paths.
        ground_ = createGroundPlan(layout_);

        // Create landscaping.
        gardens_ = createLandscaping(layout_, ground_);

        // Create the main library.
        mainLibrary_ = createMainLibrary(layout_.mainLibrary);

        // Create the reading pavilion.
        readingPavilion_ = createReadingPavilion(layout_.readingPavilion);

        // Create the children's library.
        childrenLibrary_ = createChildrenLibrary(layout_.childrenLibrary);

        // Create the custom roof.
        libraryRoof_ = createLibraryRoof(mainLibrary_);

        // Create the hinged door.
        mainDoor_ = createMainDoor(mainLibrary_.placement);

        // Create the hinged window.
        childrenWindow_ = createChildrenWindow(childrenLibrary_.placement);

        // Create bonus geometry.
        bonusGeometry_ = createBonusGeometry(layout_);

        // Register main library colliders.
        registerMainLibraryColliders(ctx, mainLibrary_);

        // Register secondary building colliders.
        buildingParts::registerColliders(ctx, readingPavilion_);

        buildingParts::registerColliders(ctx, childrenLibrary_);

        // Register children's exterior colliders.
        registerChildrenExteriorColliders(ctx, childrenLibrary_.placement);

        // Register landmark and plaza colliders.
        registerLandmarkColliders(ctx, layout_.landmark);

        // Register hinged door collider.
        registerHingedCollider(ctx, mainLibrary_.placement, mainDoor_);

        // Register hinged window collider.
        registerHingedCollider(ctx, childrenLibrary_.placement, childrenWindow_);

        // Register bonus geometry colliders.
        registerBonusColliders(ctx, bonusGeometry_);

        // Compile all static geometry once.
        compileDisplayList();

        ctx.log("Public library initialized");
        ctx.log("Static geometry compiled into display list");
    }

    void draw(const Context&) const override { glCallList(displayList_); }

private:
    SceneLayout layout_{};

    GroundPlan ground_;

    std::vector<GardenBed> gardens_;

    MainLibraryModel mainLibrary_{};

    SecondaryBuildingModel readingPavilion_{};

    SecondaryBuildingModel childrenLibrary_{};

    LibraryRoofModel libraryRoof_{};

    HingedPart mainDoor_{};

    HingedPart childrenWindow_{};

    BonusGeometryModel bonusGeometry_{};

    GLuint displayList_ = 0;

    // Compile the complete static scene.
    void compileDisplayList() {
        displayList_ = glGenLists(1);

        if (displayList_ == 0) {
            throw std::runtime_error("Failed to create scene display list");
        }

        glNewList(displayList_, GL_COMPILE);

        drawScene();

        glEndList();
    }

    // Draw all static scene geometry.
    void drawScene() const {
        // Ground and pedestrian paths.
        drawGround(layout_, ground_);

        // Gardens and trees.
        drawLandscaping(gardens_);

        // Main library and interior.
        drawMainLibrary(mainLibrary_);

        // Reading pavilion.
        buildingParts::draw(readingPavilion_);

        // Children's library and interior.
        buildingParts::draw(childrenLibrary_);

        // Children's library exterior decorations.
        drawChildrenExterior(childrenLibrary_.placement);

        // Custom sawtooth roof.
        drawLibraryRoof(libraryRoof_, mainLibrary_.placement);

        // Landmark and plaza furniture.
        drawLandmark(layout_.landmark);

        // Hinged entrance door.
        drawHingedPart(mainLibrary_.placement, mainDoor_);

        // Hinged children's library window.
        drawHingedPart(childrenLibrary_.placement, childrenWindow_);

        // Bonus geometry.
        drawBonusGeometry(bonusGeometry_);
    }
};

}  // namespace team03

CITYLAB_REGISTER_ZONE(team03::MyZone);
