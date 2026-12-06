#include <citylab/CityLab.h>

#include <array>
#include <cmath>
#include <vector>

#include "Furniture.h"
#include "CustomGeometry.h"
#include "Turbine.h"
#include "Structures.h"
#include "Mechanisms.h"

namespace team26 {
using namespace citylab;

constexpr float kGrassY = 0.01f;
constexpr float kRoadY = 0.025f;
constexpr float kPavingY = 0.035f;
constexpr float kRoadWidth = 4.0f;
constexpr float kCrossRoadSpacing = 22.0f;
constexpr float kEdgeInset = 1.0f;
constexpr float kBuildingXFraction = 0.56f;

const glm::vec3 kGrassColor{0.39f, 0.58f, 0.32f};
const glm::vec3 kRoadColor{0.23f, 0.29f, 0.32f};
const glm::vec3 kPavingColor{0.77f, 0.79f, 0.72f};

struct Surface {
    glm::vec3 center;
    glm::vec2 size;
    glm::vec3 color;
};

struct Placement {
    glm::vec3 position;
    float yaw = 0.0f;
    float scale = 1.0f;
};

struct BuildingSite {
    Placement root;
    glm::vec2 footprint;
};

struct Rail {
    glm::vec3 center;
    glm::vec3 size;
};

void applyPlacement(const Placement& placement) {
    glTranslatef(placement.position.x, placement.position.y, placement.position.z);
    glRotatef(placement.yaw, 0.0f, 1.0f, 0.0f);
    glScalef(placement.scale, placement.scale, placement.scale);
}

void drawSurface(const Surface& surface) {
    glColor3f(surface.color.r, surface.color.g, surface.color.b);
    glPushMatrix();
    glTranslatef(surface.center.x, surface.center.y, surface.center.z);
    glScalef(surface.size.x, 1.0f, surface.size.y);
    shapes::plane(1.0f, 1.0f);
    glPopMatrix();
}

glm::mat4 placementMatrix(const Placement& placement) {
    glm::mat4 matrix = glm::translate(glm::mat4(1.0f), placement.position);
    matrix = glm::rotate(matrix, glm::radians(placement.yaw), glm::vec3(0.0f, 1.0f, 0.0f));
    return glm::scale(matrix, glm::vec3(placement.scale));
}

// Init only: transform all eight corners, including for rotated roots.
void addLocalCollider(Context& ctx, const glm::mat4& root,
                      const glm::vec3& low, const glm::vec3& high) {
    glm::vec3 minimum(1.0e6f);
    glm::vec3 maximum(-1.0e6f);
    for (float x : {low.x, high.x}) {
        for (float y : {low.y, high.y}) {
            for (float z : {low.z, high.z}) {
                const glm::vec3 point(root * glm::vec4(x, y, z, 1.0f));
                minimum = glm::min(minimum, point);
                maximum = glm::max(maximum, point);
            }
        }
    }
    ctx.addCollider(minimum, maximum);
}

class WindFarmZone : public Zone {
public:
    void init(Context& ctx) override {
        const auto& plot = ctx.plot();
        halfWidth_ = plot.width * 0.5f;
        halfDepth_ = plot.depth * 0.5f;
        gateWidth_ = plot.gateWidth;
        surfaces_.clear();
        crossRoadZ_.clear();
        buildGroundLayout();
        buildSites();
        buildFurnitureLayout();
        buildTurbineLayout();
        bladeExhibit_ = {{gateWidth_ * 0.5f + 7.0f, 0.0f, halfDepth_ * 0.62f}, 0.0f, 1.0f};
        solarRoot_ = {{gateWidth_ * 0.5f + 7.0f, kSolarRootHeight, 9.0f}, 0.0f, 1.0f};
        solarSupports_ = prepareSolarSupports();
        vertexMarker_ = glm::vec3(placementMatrix(solarRoot_) * glm::vec4(kHandCalculatedVertex, 1.0f));
        buildSiteDetails();
        registerColliders(ctx);
    }

    void draw(const Context&) const override {
        drawGroundAndPaths();
        drawFurniture();
        drawLearningExhibits();
        drawFarm();
        drawBuildings();
        drawSiteDetails();
        drawVertexMarker(vertexMarker_);
    }

private:
    void buildGroundLayout() {
        surfaces_.push_back({{0.0f, kGrassY, 0.0f},
                             {2.0f * halfWidth_, 2.0f * halfDepth_}, kGrassColor});
        const float roadLength = 2.0f * (halfWidth_ - kEdgeInset);
        const float firstCrossRoad = halfDepth_ - 8.0f;
        for (float z = firstCrossRoad; z >= -halfDepth_ + 3.0f; z -= kCrossRoadSpacing) {
            crossRoadZ_.push_back(z);
            surfaces_.push_back({{0.0f, kRoadY, z}, {roadLength, kRoadWidth}, kRoadColor});
        }
        const float sideRoadX = halfWidth_ * 0.88f;
        const float lastCrossRoad = crossRoadZ_.back();
        const float sideLength = firstCrossRoad - lastCrossRoad;
        for (float side : {-1.0f, 1.0f}) {
            surfaces_.push_back({{side * sideRoadX, kRoadY, (firstCrossRoad + lastCrossRoad) * 0.5f},
                                 {kRoadWidth, sideLength}, kRoadColor});
        }
        // The entrance axis ends at the landmark's approach.
        const float axisBack = -2.0f;
        surfaces_.push_back({{0.0f, kRoadY, (halfDepth_ + axisBack) * 0.5f},
                             {gateWidth_, halfDepth_ - axisBack}, kRoadColor});
        surfaces_.push_back({{0.0f, kPavingY, -6.2f}, {3.0f, 8.4f}, kPavingColor});
    }

    void buildSites() {
        const float x = halfWidth_ * kBuildingXFraction;
        const float frontZ = halfDepth_ * 0.62f;
        const float serviceZ = halfDepth_ * 0.12f;
        buildings_ = {{
            {Placement{{-x, 0.0f, frontZ}}, {14.0f, 12.0f}},
            {Placement{{-x, 0.0f, serviceZ}}, {16.0f, 12.0f}},
            {Placement{{ x, 0.0f, frontZ}}, {14.0f, 10.0f}},
            {Placement{{ x, 0.0f, serviceZ}}, {14.0f, 12.0f}}
        }};
        for (const auto& site : buildings_) {
            const auto& p = site.root.position;
            surfaces_.push_back({{p.x, kPavingY, p.z}, site.footprint + glm::vec2(1.0f), kPavingColor});
            const float doorZ = p.z + site.footprint.y * 0.5f;
            float roadZ = crossRoadZ_.front();
            for (float candidate : crossRoadZ_) {
                if (candidate >= doorZ && candidate < roadZ) roadZ = candidate;
            }
            surfaces_.push_back({{p.x, kPavingY, (doorZ + roadZ) * 0.5f},
                                 {3.0f, roadZ - doorZ}, kPavingColor});
        }
    }

    void drawGroundAndPaths() const {
        for (const auto& surface : surfaces_) drawSurface(surface);
    }

    void buildFurnitureLayout() {
        trees_.clear();
        lamps_.clear();
        benches_.clear();
        constexpr float kTreePitch = 16.0f;
        int index = 0;
        for (float side : {-1.0f, 1.0f}) {
            for (float z = halfDepth_ - 15.0f; z > -halfDepth_ + 5.0f; z -= kTreePitch) {
                trees_.push_back({{side * (halfWidth_ - 2.0f), 0.0f, z},
                                  17.0f * index, 0.80f + 0.08f * (index % 3)});
                ++index;
            }
            for (float z : {32.0f, 10.0f, -9.0f}) {
                benches_.push_back({{side * 8.0f, 0.0f, z}, -side * 90.0f,
                                    0.92f + 0.04f * (index++ % 3)});
            }
            for (float z : {42.0f, 20.0f, -2.0f}) {
                lamps_.push_back({{side * 6.8f, 0.0f, z + 3.0f}, -side * 90.0f,
                                  0.95f + 0.05f * (index++ % 2)});
            }
            for (float z : {-24.0f, -44.0f}) {
                lamps_.push_back({{side * (halfWidth_ * 0.88f - 3.0f), 0.0f, z},
                                  side * 90.0f, 0.95f});
            }
        }
    }

    void drawFurniture() const {
        for (const auto& tree : trees_) {
            glPushMatrix(); applyPlacement(tree); drawTree(); glPopMatrix();
        }
        for (const auto& lamp : lamps_) {
            glPushMatrix(); applyPlacement(lamp); drawLamp(); glPopMatrix();
        }
        for (const auto& bench : benches_) {
            glPushMatrix(); applyPlacement(bench); drawBench(); glPopMatrix();
        }
    }

    void drawLearningExhibits() const {
        glPushMatrix();
        applyPlacement(bladeExhibit_);
        glColor3f(0.70f, 0.73f, 0.69f);
        shapes::cylinder(1.2f, 0.25f, 16);
        glTranslatef(0.0f, 0.25f, 0.0f);
        glRotatef(-12.0f, 0.0f, 0.0f, 1.0f);
        glScalef(1.8f, 4.6f, 1.0f);
        glColor3f(0.93f, 0.96f, 0.91f);
        drawBladeSection();
        glPopMatrix();

        glPushMatrix();
        applyPlacement(solarRoot_);
        drawSolarStation(solarSupports_);
        glPopMatrix();
    }

    void buildTurbineLayout() {
        const float sideX = halfWidth_ * 0.62f;
        const std::array<glm::vec3, 5> positions{{
            {0.0f, 0.0f, -halfDepth_ * 0.24f},
            {-sideX, 0.0f, -halfDepth_ * 0.36f},
            {sideX, 0.0f, -halfDepth_ * 0.36f},
            {-sideX, 0.0f, -halfDepth_ * 0.74f},
            {sideX, 0.0f, -halfDepth_ * 0.74f}
        }};
        constexpr std::array<float, 5> kHeights{{24.0f, 18.0f, 20.0f, 19.0f, 21.0f}};
        constexpr std::array<float, 5> kLengths{{8.0f, 6.2f, 6.5f, 6.3f, 6.6f}};
        constexpr std::array<float, 5> kYaws{{0.0f, 8.0f, -12.0f, 10.0f, -8.0f}};
        constexpr std::array<float, 5> kRotorAngles{{12.0f, 31.0f, -18.0f, 23.0f, -9.0f}};
        constexpr float kWidthRatio = 0.72f;
        constexpr float kDepthRatio = 2.0f / 3.0f;
        for (std::size_t i = 0; i < turbines_.size(); ++i) {
            auto& turbine = turbines_[i];
            turbine.position = positions[i];
            turbine.yaw = kYaws[i];
            turbine.towerHeight = kHeights[i];
            turbine.rotorAngle = kRotorAngles[i];
            turbine.showHatch = true;
            const float length = kLengths[i] / 4.0f;
            float width = 1.3f;
            float depth = 1.0f;
            for (std::size_t segment = 0; segment < turbine.segments.size(); ++segment) {
                turbine.segments[segment] = {{width, length, depth},
                                             {0.0f, length * static_cast<float>(segment), 0.0f}};
                width *= kWidthRatio;
                depth *= kDepthRatio;
            }
            prepareTurbine(turbine);
            if (i != 0) {
                const float frontOfBase = turbine.position.z + 1.6f;  // Overlap the pedestal rim.
                float roadZ = crossRoadZ_.front();
                for (float candidate : crossRoadZ_) {
                    if (candidate >= frontOfBase && candidate < roadZ) roadZ = candidate;
                }
                surfaces_.push_back({{turbine.position.x, kPavingY, (frontOfBase + roadZ) * 0.5f},
                                     {2.0f, roadZ - frontOfBase}, kPavingColor});
            }
        }
    }

    void drawFarm() const {
        glPushMatrix();
        applyPlacement(farmRoot_);
        for (const auto& turbine : turbines_) drawTurbine(turbine);
        glPopMatrix();
    }

    void drawBuildings() const {
        using DrawStructure = void (*)();
        constexpr std::array<DrawStructure, 4> kDrawers{{
            drawControlBuilding, drawMaintenanceGarage, drawVisitorCenter, drawSubstation
        }};
        for (std::size_t i = 0; i < buildings_.size(); ++i) {
            glPushMatrix();
            applyPlacement(buildings_[i].root);
            kDrawers[i]();
            glPopMatrix();
        }
    }

    void registerColliders(Context& ctx) const {
        constexpr std::array<glm::vec3, 3> kBodyMin{{
            {-6.2f, 0.18f, -4.9f}, {-7.0f, 0.18f, -5.0f}, {-6.0f, 0.18f, -4.2f}
        }};
        constexpr std::array<glm::vec3, 3> kBodyMax{{
            {6.2f, 7.18f, 3.7f}, {7.0f, 4.48f, 4.0f}, {6.0f, 3.08f, 2.8f}
        }};
        for (std::size_t i = 0; i < buildings_.size(); ++i) {
            const auto& site = buildings_[i];
            const glm::mat4 root = placementMatrix(site.root);
            const glm::vec2 half = site.footprint * 0.5f;
            addLocalCollider(ctx, root, {-half.x, 0.0f, -half.y}, {half.x, 0.18f, half.y});
            if (i < kBodyMin.size()) addLocalCollider(ctx, root, kBodyMin[i], kBodyMax[i]);
            if (i == 0 || i == 2) {
                const float columnX = i == 0 ? 1.75f : 2.1f;
                const float columnZ = i == 0 ? 5.3f : 4.5f;
                for (float x : {-columnX, columnX}) {
                    addLocalCollider(ctx, root, {x - 0.08f, 0.18f, columnZ - 0.08f},
                                     {x + 0.08f, 2.6f, columnZ + 0.08f});
                }
            }
            if (i == 3) {
                for (float x : {-3.0f, 3.0f}) {
                    addLocalCollider(ctx, root, {x - 1.6f, 0.2f, -2.82f},
                                     {x + 1.6f, 3.46f, 1.22f});
                }
                addLocalCollider(ctx, root, {-1.0f, 0.2f, 3.2f}, {1.0f, 1.6f, 4.3f});
            }
        }
        for (const auto& turbine : turbines_) {
            const Placement turbineRoot{turbine.position, turbine.yaw, 1.0f};
            const glm::mat4 root = placementMatrix(farmRoot_) * placementMatrix(turbineRoot);
            addLocalCollider(ctx, root, {-1.8f, 0.0f, -1.8f}, {1.8f, 0.28f, 1.8f});
            addLocalCollider(ctx, root, {-1.05f, 0.28f, -1.05f}, {1.05f, turbine.towerHeight, 1.05f});
        }
        for (const auto& bench : benches_) {
            addLocalCollider(ctx, placementMatrix(bench), {-1.2f, 0.0f, -0.35f}, {1.2f, 1.11f, 0.35f});
        }
    }

    void addFenceRun(const glm::vec3& start, const glm::vec3& finish) {
        constexpr float kPostSpacing = 6.0f;
        constexpr float kRailThickness = 0.065f;
        const glm::vec3 delta = finish - start;
        const int spans = static_cast<int>(std::ceil(glm::length(delta) / kPostSpacing));
        const glm::vec3 step = delta / static_cast<float>(spans);
        for (int i = 0; i <= spans; ++i) {
            const glm::vec3 position = start + step * static_cast<float>(i);
            bool duplicate = false;
            for (const auto& post : fencePosts_) {
                if (glm::length(post.position - position) < 0.1f) duplicate = true;
            }
            if (!duplicate) fencePosts_.push_back({position, 0.0f, 1.0f});
            if (i == spans) continue;
            const glm::vec3 center = position + step * 0.5f;
            const glm::vec3 size{std::abs(step.x) + kRailThickness, kRailThickness,
                                 std::abs(step.z) + kRailThickness};
            for (float y : {0.65f, 1.30f}) rails_.push_back({center + glm::vec3(0.0f, y, 0.0f), size});
        }
    }

    void buildSiteDetails() {
        fencePosts_.clear();
        rails_.clear();
        meadowBeds_.clear();
        const float x = halfWidth_ - kEdgeInset;
        const float z = halfDepth_ - kEdgeInset;
        const float opening = gateWidth_ * 0.5f + 0.55f;
        addFenceRun({-x, 0.0f, z}, {-opening, 0.0f, z});
        addFenceRun({opening, 0.0f, z}, {x, 0.0f, z});
        addFenceRun({-x, 0.0f, -z}, {x, 0.0f, -z});
        addFenceRun({-x, 0.0f, -z}, {-x, 0.0f, z});
        addFenceRun({x, 0.0f, -z}, {x, 0.0f, z});
        constexpr float kMarkingY = 0.045f;
        for (float markZ = halfDepth_ - 5.0f; markZ > 0.0f; markZ -= 6.0f) {
            surfaces_.push_back({{0.0f, kMarkingY, markZ}, {0.14f, 2.2f}, kCream});
        }
        int index = 0;
        for (float bedZ = halfDepth_ - 15.0f; bedZ > -halfDepth_ + 5.0f; bedZ -= kCrossRoadSpacing) {
            for (float bedX = -halfWidth_ + 8.0f; bedX < halfWidth_ - 6.0f; bedX += 12.0f) {
                if (std::abs(bedX) < 10.0f || std::abs(std::abs(bedX) - halfWidth_ * 0.88f) < 4.0f) continue;
                bool occupied = false;
                for (const auto& site : buildings_) {
                    const auto& center = site.root.position;
                    if (std::abs(bedX - center.x) < site.footprint.x * 0.5f + 3.0f &&
                        std::abs(bedZ - center.z) < site.footprint.y * 0.5f + 3.0f) occupied = true;
                }
                for (const auto& turbine : turbines_) {
                    if (std::abs(bedX - turbine.position.x) < 4.0f &&
                        std::abs(bedZ - turbine.position.z) < 4.0f) occupied = true;
                }
                if (!occupied) {
                    meadowBeds_.push_back({{bedX, 0.0f, bedZ}, (index % 2 == 0 ? -8.0f : 8.0f),
                                           0.90f + 0.05f * (index % 3)});
                    ++index;
                }
            }
        }
    }

    void drawSiteDetails() const {
        for (const auto& post : fencePosts_) {
            glPushMatrix(); applyPlacement(post); drawFencePost(); glPopMatrix();
        }
        for (const auto& rail : rails_) furnitureBox(rail.center, rail.size, kMetal);
        for (const auto& bed : meadowBeds_) {
            glPushMatrix(); applyPlacement(bed); drawMeadowBed(); glPopMatrix();
        }
    }

    float halfWidth_ = 0.0f;
    float halfDepth_ = 0.0f;
    float gateWidth_ = 0.0f;
    std::vector<Surface> surfaces_;
    std::vector<float> crossRoadZ_;
    std::array<BuildingSite, 4> buildings_{};
    std::vector<Placement> trees_;
    std::vector<Placement> lamps_;
    std::vector<Placement> benches_;
    Placement bladeExhibit_{};
    Placement solarRoot_{};
    SolarSupports solarSupports_{};
    glm::vec3 vertexMarker_{};
    // Change only this root to move or turn the complete turbine group.
    Placement farmRoot_{{0.0f, 0.0f, 0.0f}, 0.0f, 1.0f};
    std::array<TurbineData, 5> turbines_{};
    std::vector<Placement> fencePosts_;
    std::vector<Rail> rails_;
    std::vector<Placement> meadowBeds_;
};
}  // namespace team26

CITYLAB_REGISTER_ZONE(team26::WindFarmZone);
