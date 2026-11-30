#include "ReadingPavilion.h"

#include "common/Colors.h"
#include "scene/Interior.h"

namespace team03 {

namespace {

constexpr float FloorThickness = 0.12f;

constexpr float ColumnWidth = 0.45f;
constexpr float ColumnMargin = 1.2f;

constexpr float BeamHeight = 0.30f;
constexpr float BeamDepth = 0.35f;

constexpr float SlatHeight = 0.30f;
constexpr float SlatWidth = 0.28f;

constexpr int SlatCount = 12;

constexpr float RailingHeight = 1.0f;
constexpr float RailingThickness = 0.15f;

}  // namespace

SecondaryBuildingModel createReadingPavilion(const BuildingPlacement& placement) {
    SecondaryBuildingModel model{};

    model.placement = placement;

    using buildingParts::addBlock;

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    const float height = placement.dimensions.y;

    const float columnTop = height - BeamHeight - SlatHeight;

    const float beamTop = columnTop + BeamHeight;

    // 1. Floor platform.
    addBlock(model, -halfWidth, halfWidth, 0.0f, FloorThickness, -halfDepth, halfDepth, colors::Concrete);

    // 2. Column positions.
    const float columnXs[] = {-halfWidth + ColumnMargin, halfWidth - ColumnMargin};

    const float rowZs[] = {-halfDepth + ColumnMargin, 0.0f, halfDepth - ColumnMargin};

    // 3. Six wooden columns.
    for (float x : columnXs) {
        for (float z : rowZs) {
            addBlock(model, x - ColumnWidth / 2.0f, x + ColumnWidth / 2.0f, FloorThickness, columnTop,
                     z - ColumnWidth / 2.0f, z + ColumnWidth / 2.0f, colors::DarkWood);
        }
    }

    // 4. Three horizontal support beams.
    for (float z : rowZs) {
        addBlock(model, -halfWidth, halfWidth, columnTop, beamTop, z - BeamDepth / 2.0f, z + BeamDepth / 2.0f,
                 colors::DarkWood);
    }

    // 5. Repeated roof slats.
    const float spacing = placement.dimensions.x / SlatCount;

    for (int i = 0; i < SlatCount; ++i) {
        const float x = -halfWidth + (i + 0.5f) * spacing;

        addBlock(model, x - SlatWidth / 2.0f, x + SlatWidth / 2.0f, beamTop, height, -halfDepth, halfDepth,
                 colors::LightWood);
    }

    // 6. Rear railings.
    const float rearZ = -halfDepth + ColumnMargin;

    addBlock(model, -halfWidth + ColumnMargin, -1.5f, FloorThickness + RailingHeight - 0.15f,
             FloorThickness + RailingHeight, rearZ - RailingThickness / 2.0f, rearZ + RailingThickness / 2.0f,
             colors::DarkWood);

    addBlock(model, 1.5f, halfWidth - ColumnMargin, FloorThickness + RailingHeight - 0.15f,
             FloorThickness + RailingHeight, rearZ - RailingThickness / 2.0f, rearZ + RailingThickness / 2.0f,
             colors::DarkWood);

    // 7. Create the reading pavilion furniture.
    model.furniture = createReadingInterior();

    return model;
}

}  // namespace team03
