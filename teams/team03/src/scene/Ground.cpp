#include "Ground.h"

#include "common/Colors.h"
#include "common/Drawing.h"

#include <citylab/CityLab.h>

namespace team03 {

namespace {

constexpr float GroundHeight = 0.01f;
constexpr float PathHeight = 0.025f;
constexpr float LibraryApronDepth = 4.0f;
constexpr float LibraryApronHalfWidth = 12.0f;
constexpr float PlazaBackOffset = 5.0f;
constexpr float PlazaFrontOffset = 9.0f;
constexpr float SideEntranceMargin = 2.0f;

void drawPatch(const GroundPatch& patch) {
    const float width = patch.maxX - patch.minX;
    const float depth = patch.maxZ - patch.minZ;

    const float centerX = (patch.minX + patch.maxX) / 2.0f;

    const float centerZ = (patch.minZ + patch.maxZ) / 2.0f;

    glPushMatrix();

    drawing::setColor(colors::Path);

    glTranslatef(centerX, PathHeight, centerZ);

    citylab::shapes::plane(width, depth);

    glPopMatrix();
}

}  // namespace

GroundPlan createGroundPlan(const SceneLayout& layout) {
    GroundPlan ground;

    const float pathHalfWidth = layout.mainPathWidth / 2.0f;

    const float libraryFront = layout.mainLibrary.position.z + layout.mainLibrary.dimensions.z / 2.0f;

    const float sideBuildingFront = layout.readingPavilion.position.z + layout.readingPavilion.dimensions.z / 2.0f;

    const float plazaBack = layout.landmark.position.z - PlazaBackOffset;

    const float plazaFront = layout.landmark.position.z + PlazaFrontOffset;

    const float plazaHalfWidth = layout.landmark.position.x + layout.landmark.dimensions.x / 2.0f + 5.5f;

    // Main library entrance apron.
    ground.paths.push_back(
        {-LibraryApronHalfWidth, LibraryApronHalfWidth, libraryFront, libraryFront + LibraryApronDepth});

    // Main pedestrian path.
    ground.paths.push_back({-pathHalfWidth, pathHalfWidth, libraryFront + LibraryApronDepth, plazaBack});

    // Path to the reading pavilion.
    ground.paths.push_back(
        {layout.readingPavilion.position.x - SideEntranceMargin, -pathHalfWidth, sideBuildingFront, plazaBack});

    // Path to the children's library.
    ground.paths.push_back(
        {pathHalfWidth, layout.childrenLibrary.position.x + SideEntranceMargin, sideBuildingFront, plazaBack});

    // Entrance plaza.
    ground.paths.push_back({-plazaHalfWidth, plazaHalfWidth, plazaBack, plazaFront});

    // Connect the plaza to the city gate.
    ground.paths.push_back({-pathHalfWidth, pathHalfWidth, plazaFront, layout.halfDepth});

    return ground;
}

void drawGround(const SceneLayout& layout, const GroundPlan& ground) {
    // Draw the grass surface.
    glPushMatrix();

    drawing::setColor(colors::Grass);

    glTranslatef(0.0f, GroundHeight, 0.0f);

    citylab::shapes::plane(layout.width, layout.depth);

    glPopMatrix();

    // Draw all pedestrian surfaces.
    for (const auto& patch : ground.paths) {
        drawPatch(patch);
    }
}

}  // namespace team03
