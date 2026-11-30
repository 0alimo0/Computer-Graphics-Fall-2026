#include "ChildrenLibrary.h"

#include "common/Colors.h"
#include "scene/Interior.h"

namespace team03 {

namespace {

constexpr float FloorThickness = 0.12f;
constexpr float WallThickness = 0.30f;
constexpr float RoofThickness = 0.40f;

constexpr float DoorWidth = 4.0f;
constexpr float DoorHeight = 2.70f;

constexpr float WindowBottom = 0.90f;
constexpr float WindowTop = 3.40f;

constexpr float FrameWidth = 0.25f;

constexpr int WindowsPerSide = 2;

constexpr Color Yellow{0.90f, 0.68f, 0.33f};
constexpr Color Blue{0.44f, 0.66f, 0.73f};
constexpr Color Coral{0.84f, 0.51f, 0.42f};
constexpr Color Green{0.57f, 0.68f, 0.46f};

constexpr Color RoofColor{0.42f, 0.60f, 0.57f};

constexpr Color FrameColors[] = {Yellow, Blue, Coral, Green};

void addWindowBay(SecondaryBuildingModel& model, float left, float right, float frontZ, float wallTop,
                  const Color& frameColor) {
    using buildingParts::addBlock;

    const float backZ = frontZ - WallThickness;

    // Lower wall.
    addBlock(model, left, right, FloorThickness, WindowBottom, backZ, frontZ, colors::White);

    // Upper wall.
    addBlock(model, left, right, WindowTop, wallTop, backZ, frontZ, colors::White);

    // Left frame.
    addBlock(model, left, left + FrameWidth, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Right frame.
    addBlock(model, right - FrameWidth, right, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Window sill.
    addBlock(model, left + FrameWidth, right - FrameWidth, WindowBottom, WindowBottom + FrameWidth, backZ, frontZ,
             frameColor);

    // Upper frame.
    addBlock(model, left + FrameWidth, right - FrameWidth, WindowTop - FrameWidth, WindowTop, backZ, frontZ,
             frameColor);

    // Window panel.
    addBlock(model, left + FrameWidth, right - FrameWidth, WindowBottom + FrameWidth, WindowTop - FrameWidth,
             frontZ - 0.15f, frontZ - 0.08f, colors::Glass);
}

}  // namespace

SecondaryBuildingModel createChildrenLibrary(const BuildingPlacement& placement) {
    SecondaryBuildingModel model{};

    model.placement = placement;

    using buildingParts::addBlock;

    const float halfWidth = placement.dimensions.x / 2.0f;

    const float halfDepth = placement.dimensions.z / 2.0f;

    const float height = placement.dimensions.y;

    const float wallTop = height - RoofThickness;

    const float halfDoor = DoorWidth / 2.0f;

    // 1. Floor.
    addBlock(model, -halfWidth, halfWidth, 0.0f, FloorThickness, -halfDepth, halfDepth, colors::Concrete);

    // 2. Left wall.
    addBlock(model, -halfWidth, -halfWidth + WallThickness, FloorThickness, wallTop, -halfDepth, halfDepth,
             colors::White);

    // 3. Right wall.
    addBlock(model, halfWidth - WallThickness, halfWidth, FloorThickness, wallTop, -halfDepth, halfDepth,
             colors::White);

    // 4. Rear wall.
    addBlock(model, -halfWidth + WallThickness, halfWidth - WallThickness, FloorThickness, wallTop, -halfDepth,
             -halfDepth + WallThickness, colors::White);

    // 5. Front windows.
    const float bayWidth = (halfWidth - WallThickness - halfDoor) / WindowsPerSide;

    for (int i = 0; i < WindowsPerSide; ++i) {
        const float left = -halfWidth + WallThickness + i * bayWidth;

        addWindowBay(model, left, left + bayWidth, halfDepth, wallTop, FrameColors[i]);

        const float right = halfDoor + i * bayWidth;

        addWindowBay(model, right, right + bayWidth, halfDepth, wallTop, FrameColors[i + WindowsPerSide]);
    }

    // 6. Wall above the open entrance.
    addBlock(model, -halfDoor, halfDoor, DoorHeight, wallTop, halfDepth - WallThickness, halfDepth, colors::White);

    // 7. Entrance canopy.
    addBlock(model, -3.0f, 3.0f, DoorHeight + 0.10f, DoorHeight + 0.35f, halfDepth, halfDepth + 1.25f, RoofColor);

    // 8. Lower roof slab.
    addBlock(model, -halfWidth, halfWidth, wallTop, wallTop + 0.20f, -halfDepth, halfDepth, colors::Concrete);

    // 9. Colored roof layer.
    addBlock(model, -halfWidth, halfWidth, wallTop + 0.20f, height, -halfDepth, halfDepth, RoofColor);

    // 10. Create children's furniture.
    model.furniture = createChildrenInterior();

    return model;
}

}  // namespace team03
