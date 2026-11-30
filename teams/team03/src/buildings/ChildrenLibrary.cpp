#include "ChildrenLibrary.h"

#include "common/Colors.h"
#include "objects/HingedParts.h"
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
constexpr float MullionWidth = 0.12f;
constexpr float OpeningClearance = 0.01f;

constexpr int WindowsPerSide = 2;

constexpr Color Yellow{0.90f, 0.68f, 0.33f};
constexpr Color Blue{0.44f, 0.66f, 0.73f};
constexpr Color Coral{0.84f, 0.51f, 0.42f};
constexpr Color Green{0.57f, 0.68f, 0.46f};

constexpr Color RoofColor{0.42f, 0.60f, 0.57f};

constexpr Color FrameColors[] = {Yellow, Blue, Coral, Green};

void addWindowBay(SecondaryBuildingModel& model, float left, float right, float frontZ, float wallTop,
                  const Color& frameColor, const HingedPart* hingedWindow = nullptr) {
    using buildingParts::addBlock;

    const float backZ = frontZ - WallThickness;

    const float innerLeft = left + FrameWidth;

    const float innerRight = right - FrameWidth;

    const float innerBottom = WindowBottom + FrameWidth;

    const float innerTop = WindowTop - FrameWidth;

    // Lower wall.
    addBlock(model, left, right, FloorThickness, WindowBottom, backZ, frontZ, colors::White);

    // Upper wall.
    addBlock(model, left, right, WindowTop, wallTop, backZ, frontZ, colors::White);

    // Left frame.
    addBlock(model, left, innerLeft, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Right frame.
    addBlock(model, innerRight, right, WindowBottom, WindowTop, backZ, frontZ, frameColor);

    // Window sill.
    addBlock(model, innerLeft, innerRight, WindowBottom, innerBottom, backZ, frontZ, frameColor);

    // Upper frame.
    addBlock(model, innerLeft, innerRight, innerTop, WindowTop, backZ, frontZ, frameColor);

    if (hingedWindow == nullptr) {
        // Standard fixed window panel.
        addBlock(model, innerLeft, innerRight, innerBottom, innerTop, frontZ - 0.15f, frontZ - 0.08f, colors::Glass);

        return;
    }

    // Reserve an opening for the hinged panel.
    const float openingLeft = hingedWindow->position.x - hingedWindow->dimensions.x / 2.0f - OpeningClearance;

    // Fixed section of the window.
    addBlock(model, innerLeft, openingLeft - MullionWidth, innerBottom, innerTop, frontZ - 0.15f, frontZ - 0.08f,
             colors::Glass);

    // Vertical separator.
    addBlock(model, openingLeft - MullionWidth, openingLeft, innerBottom, innerTop, backZ, frontZ, frameColor);

    // The remaining opening is intentionally empty.
    // The hinged panel is drawn separately.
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

    const HingedPart hingedWindow = createChildrenWindow(placement);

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

        // Standard windows on the left.
        addWindowBay(model, left, left + bayWidth, halfDepth, wallTop, FrameColors[i]);

        const float right = halfDoor + i * bayWidth;

        // The rightmost window has a hinged panel.
        const bool hasHingedPanel = i == WindowsPerSide - 1;

        addWindowBay(model, right, right + bayWidth, halfDepth, wallTop, FrameColors[i + WindowsPerSide],
                     hasHingedPanel ? &hingedWindow : nullptr);
    }

    // 6. Wall above the open entrance.
    addBlock(model, -halfDoor, halfDoor, DoorHeight, wallTop, halfDepth - WallThickness, halfDepth, colors::White);

    // 7. Entrance canopy.
    addBlock(model, -3.0f, 3.0f, DoorHeight + 0.10f, DoorHeight + 0.35f, halfDepth, halfDepth + 1.25f, RoofColor);

    // 8. Lower roof slab.
    addBlock(model, -halfWidth, halfWidth, wallTop, wallTop + 0.20f, -halfDepth, halfDepth, colors::Concrete);

    // 9. Colored roof layer.
    addBlock(model, -halfWidth, halfWidth, wallTop + 0.20f, height, -halfDepth, halfDepth, RoofColor);

    // 10. Children's furniture.
    model.furniture = createChildrenInterior();

    return model;
}

}  // namespace team03
