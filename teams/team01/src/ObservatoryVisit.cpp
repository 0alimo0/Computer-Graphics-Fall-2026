#include "ObservatoryVisit.h"

#include <algorithm>
#include <cmath>
#include <vector>

namespace team01::observatory {
namespace {

using namespace mesh;
using namespace citylab;

constexpr Color steel{0.25f, 0.34f, 0.41f};
constexpr Color ivory{0.79f, 0.80f, 0.75f};
constexpr Color timber{0.52f, 0.35f, 0.22f};
constexpr Color amber{0.93f, 0.69f, 0.31f};
constexpr Color graphite{0.095f, 0.14f, 0.21f};

constexpr float back = -3.45f;
constexpr float front = 4.95f;
constexpr float stairLeft = 9.40f;
constexpr float centerLeft = 12.54f;
constexpr float centerRight = 12.80f;
constexpr float stairRight = 15.90f;
constexpr float upperFlightLeft = 13.88f;
constexpr float landingBack = -6.00f;
constexpr float terraceHalf = 8.90f;
constexpr float terraceFront = 22.20f;
constexpr float terraceBack = 12.65f;
constexpr float roof = levels.back();
constexpr float orbitersZ = 19.55f;
constexpr float viewerZ = 17.50f;
constexpr std::array<float, 4> scopeXs{-6.35f, -2.13f, 2.13f, 6.35f};
constexpr float roofRadius = 18.55f;
constexpr float deckGap = .501f;
constexpr float slabRadius = innerRadius + .14f;

struct Opening { float left, right, back, front; };
constexpr Opening atrium{stairLeft, stairRight, landingBack, front};
constexpr Opening roofOpening{upperFlightLeft, stairRight, -2.27f, front};

float rightFlightStart(std::size_t level) {
    return level + 2 == levels.size() ? upperFlightLeft : centerRight;
}

struct Block {
    float x0, x1, z0, z1, bottom, top;
    void draw() const {
        box((x0 + x1) / 2, (bottom + top) / 2, (z0 + z1) / 2,
            x1 - x0, top - bottom, z1 - z0);
    }
    void collide(Context& ctx, const PlotLayout& plot) const {
        ctx.addCollider({plot.observatoryX + x0, bottom, plot.observatoryZ + z0},
                        {plot.observatoryX + x1, top, plot.observatoryZ + z1});
    }
};

// The same tread extents are sent to the renderer and the walking collision engine.
template<class Emit>
void stairGeometry(const Emit& emit) {
    constexpr int steps = stairTreads;
    for (std::size_t level = 0; level + 1 < levels.size(); ++level) {
        const float y = levels[level], top = levels[level + 1];
        const float mid = (y + top) / 2;
        emit(Block{stairLeft, stairRight, landingBack, back, mid - .22f, mid}, false);
        for (const int flight : {0, 1}) {
            const float x0 = flight == 0 ? stairLeft : rightFlightStart(level);
            const float x1 = flight == 0 ? centerLeft : stairRight;
            const float base = flight == 0 ? y : mid;
            for (int step = 0; step < steps; ++step) {
                const float a = static_cast<float>(step) / steps;
                const float b = static_cast<float>(step + 1) / steps;
                const float topY = base + (top - y) * .5f * b;
                const float z0 = flight == 0 ? front + (back - front) * b : back + (front - back) * a;
                const float z1 = flight == 0 ? front + (back - front) * a : back + (front - back) * b;
                emit(Block{x0, x1, z0, z1, topY - .24f, topY}, true);
            }
        }
    }
}

void drawTread(const Block& step, bool firstFlight) {
    const float z = firstFlight ? step.z1 : step.z0;
    const float direction = firstFlight ? 1.f : -1.f;
    tint(ivory);
    glBegin(GL_QUADS);
    glNormal3f(0, 1, 0);
    glVertex3f(step.x0, step.top, step.z1);
    glVertex3f(step.x1, step.top, step.z1);
    glVertex3f(step.x1, step.top, step.z0);
    glVertex3f(step.x0, step.top, step.z0);
    tint(timber);
    glNormal3f(0, 0, direction);
    const float left = firstFlight ? step.x0 : step.x1;
    const float right = firstFlight ? step.x1 : step.x0;
    glVertex3f(left, step.bottom, z);
    glVertex3f(right, step.bottom, z);
    glVertex3f(right, step.top, z);
    glVertex3f(left, step.top, z);
    tint(bronze);
    glNormal3f(0, 1, 0);
    const float inset = z - .048f * direction;
    const float near = std::max(z, inset), far = std::min(z, inset);
    glVertex3f(step.x0 + .07f, step.top + .003f, near);
    glVertex3f(step.x1 - .07f, step.top + .003f, near);
    glVertex3f(step.x1 - .07f, step.top + .003f, far);
    glVertex3f(step.x0 + .07f, step.top + .003f, far);
    glEnd();
}

void rail(glm::vec3 a, glm::vec3 b, float thickness) {
    const glm::vec3 delta = b - a;
    const auto middle = (a + b) * .5f;
    glPushMatrix();
    glTranslatef(middle.x, middle.y, middle.z);
    glRotatef(-std::atan2(delta.z, delta.x) * 180.f / pi, 0, 1, 0);
    glRotatef(std::atan2(delta.y, std::hypot(delta.x, delta.z)) * 180.f / pi, 0, 0, 1);
    shapes::box(glm::length(delta), thickness, thickness);
    glPopMatrix();
}

void stairSoffit(float left, float right, float backY, float frontY) {
    // A continuous timber lining finishes the underside of each stone flight.
    const auto normal = glm::normalize(glm::vec3{0, back - front, frontY - backY});
    tint(timber);
    glBegin(GL_QUADS);
    glNormal3f(normal.x, normal.y, normal.z);
    glVertex3f(left, backY - .16f, back);
    glVertex3f(right, backY - .16f, back);
    glVertex3f(right, frontY - .16f, front);
    glVertex3f(left, frontY - .16f, front);
    glEnd();
}

template<class Emit>
void flatGuards(const Emit& emit) {
    for (const float y : {levels[1], levels[2]}) {
        for (const float x : {atrium.left - .10f, atrium.right})
            emit(Block{x, x + .10f, atrium.back, atrium.front, y, y + 1.12f});
        emit(Block{atrium.left, atrium.right, atrium.back - .10f, atrium.back, y, y + 1.12f});
    }
    for (std::size_t level = 0; level + 1 < levels.size(); ++level) {
        const float mid = (levels[level] + levels[level + 1]) / 2;
        emit(Block{stairLeft, stairRight, landingBack, landingBack + .12f, mid, mid + 1.12f});
        for (const float x : {stairLeft, stairRight - .10f})
            emit(Block{x, x + .10f, landingBack, back, mid, mid + 1.12f});
    }
    constexpr float deckTop = roof + .025f;
    for (const float x : {-terraceHalf, terraceHalf - .12f})
        emit(Block{x, x + .12f, 16.22f, terraceFront, deckTop, deckTop + 1.19f});
    emit(Block{-terraceHalf, terraceHalf, terraceFront - .12f, terraceFront, deckTop, deckTop + 1.19f});
}

// Recessed roof lobby around the last flight. Its south-facing opening leads onto the terrace.
template<class Emit>
void rooftopLobby(const Emit& emit) {
    constexpr float wallTop = roof + 2.95f;
    constexpr float end = front + .37f;
    constexpr float rear = roofOpening.back - .20f;
    emit(Block{roofOpening.left - .16f, roofOpening.left, rear, end, roof - .06f, wallTop});
    emit(Block{roofOpening.right, roofOpening.right + .16f, rear, end, roof - .06f, wallTop});
    emit(Block{roofOpening.left, roofOpening.right, rear, roofOpening.back, roof - .06f, wallTop});
    emit(Block{roofOpening.left - .22f, roofOpening.right + .22f, rear - .06f, end + .16f, wallTop, wallTop + .21f});
}

void drawFlatGuard(const Block& guard) {
    const bool across = guard.x1 - guard.x0 > guard.z1 - guard.z0;
    const float top = guard.top;
    const float start = across ? guard.x0 : guard.z0;
    const float end = across ? guard.x1 : guard.z1;
    const float mid = across ? (guard.z0 + guard.z1) / 2 : (guard.x0 + guard.x1) / 2;
    tint(bronze);
    if (across) rail({start, top, mid}, {end, top, mid}, .096f);
    else rail({mid, top, start}, {mid, top, end}, .096f);
    tint(steel);
    if (across) rail({start, top - .52f, mid}, {end, top - .52f, mid}, .067f);
    else rail({mid, top - .52f, start}, {mid, top - .52f, end}, .067f);
    for (const float at : {start + .075f, (start + end) / 2, end - .075f}) {
        if (across) box(at, (guard.bottom + top) / 2, mid, .115f, top - guard.bottom, .13f);
        else box(mid, (guard.bottom + top) / 2, at, .13f, top - guard.bottom, .115f);
    }
}

template<class Emit>
void roofGuards(const Emit& emit) {
    emit(wallSpan(deckGap, 2 * pi - deckGap, roofRadius - .21f, roofRadius, roof, roof + 1.16f, 28));
}

// Clip the circular slab into four convex pieces around each stair opening.
using Outline = std::vector<glm::vec2>;

Outline clip(const Outline& polygon, int axis, float limit, bool above) {
    Outline outline;
    const auto inside = [=](glm::vec2 p) { return above ? p[axis] >= limit : p[axis] <= limit; };
    for (std::size_t i = 0; i < polygon.size(); ++i) {
        const auto a = polygon[i], b = polygon[(i + 1) % polygon.size()];
        if (inside(a)) outline.push_back(a);
        if (inside(a) != inside(b)) outline.push_back(a + (b - a) * ((limit - a[axis]) / (b[axis] - a[axis])));
    }
    return outline;
}

void slab(float radius, float height, const Opening* opening) {
    constexpr int sides = 48;
    const float base = std::max(0.f, height - .24f);
    glPushMatrix();
    glTranslatef(0, base, 0);
    shapes::cylinder(radius, height - base, sides, opening == nullptr);
    glPopMatrix();
    if (!opening) return;

    Outline circle;
    for (int i = 0; i < sides; ++i) {
        const float angle = 2 * pi * i / sides;
        circle.emplace_back(radius * std::cos(angle), -radius * std::sin(angle));
    }
    const auto band = clip(clip(circle, 1, opening->back, true), 1, opening->front, false);
    const auto surface = [&](const Outline& polygon) {
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0, 1, 0);
        for (const auto p : polygon) glVertex3f(p.x, height, p.y);
        glEnd();
        glBegin(GL_TRIANGLE_FAN);
        glNormal3f(0, -1, 0);
        for (auto v = polygon.rbegin(); v != polygon.rend(); ++v) glVertex3f(v->x, base, v->y);
        glEnd();
    };
    surface(clip(circle, 1, opening->back, false));
    surface(clip(circle, 1, opening->front, true));
    surface(clip(band, 0, opening->left, false));
    surface(clip(band, 0, opening->right, true));
}

void deckColliders(Context& ctx, const PlotLayout& plot, float y, float radius, const Opening* hole) {
    const float bottom = std::max(0.f, y - .24f);
    std::vector<float> bands{-radius, -11.5f, -6.7f, 0.f, 7.6f, 12.f, radius};
    if (hole) {
        bands.push_back(hole->back);
        bands.push_back(hole->front);
        std::sort(bands.begin(), bands.end());
    }
    for (std::size_t i = 1; i < bands.size(); ++i) {
        const float z0 = bands[i - 1], z1 = bands[i];
        const float nearest = std::clamp(0.f, z0, z1);
        const float width = std::sqrt(radius * radius - nearest * nearest);
        if (hole && z0 >= hole->back && z1 <= hole->front) {
            Block{-width, hole->left, z0, z1, bottom, y}.collide(ctx, plot);
            if (width > hole->right) Block{hole->right, width, z0, z1, bottom, y}.collide(ctx, plot);
        } else {
            Block{-width, width, z0, z1, bottom, y}.collide(ctx, plot);
        }
    }
}

const Opening* floorOpening(std::size_t level) {
    if (level == 0) return nullptr;
    return level + 1 == levels.size() ? &roofOpening : &atrium;
}

struct UV { float u0, v0, u1, v1; };

UV tile(int index, int rows) {
    const float dv = 1.f / rows;
    constexpr float gap = 2.f / 1024;
    const float u = (index % 2) * .5f;
    const float v = 1.f - ((index / 2) + 1) * dv;
    return {u + gap, v + gap, u + .5f - gap, v + dv - gap};
}

void panel(GLuint texture, float width, float height, UV uv = {0, 0, 1, 1}) {
    tint(graphite);
    box(0, 0, 0, width + .13f, height + .13f, .10f);
    if (!texture) return;
    glPushAttrib(GL_ENABLE_BIT | GL_TEXTURE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texture);
    glColor3f(1, 1, 1);
    glBegin(GL_QUADS);
    glTexCoord2f(uv.u0, uv.v0); glVertex3f(-width / 2, -height / 2, .055f);
    glTexCoord2f(uv.u1, uv.v0); glVertex3f( width / 2, -height / 2, .055f);
    glTexCoord2f(uv.u1, uv.v1); glVertex3f( width / 2,  height / 2, .055f);
    glTexCoord2f(uv.u0, uv.v1); glVertex3f(-width / 2,  height / 2, .055f);
    glEnd();
    glPopAttrib();
}

void mountedPanel(GLuint image, glm::vec3 position, float angle, float w, float h,
                  UV uv = {0, 0, 1, 1}) {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glRotatef(angle, 0, 1, 0);
    panel(image, w, h, uv);
    glPopMatrix();
}

void exhibit(GLuint image, float y, float angle) {
    glPushMatrix();
    glRotatef(angle, 0, 1, 0);
    glTranslatef(0, y + 2.62f, innerRadius - .74f);
    glRotatef(180, 0, 1, 0);
    tint(timber);
    box(0, 0, -.17f, 5.36f, 4.28f, .31f);
    panel(image, 4.95f, 3.50f);
    tint(amber);
    box(0, 1.94f, .07f, 4.82f, .045f, .09f);
    glPopMatrix();
}

void bench(float x, float y, float z) {
    tint(timber);
    box(x, y + .48f, z, 2.12f, .12f, .60f);
    tint(steel);
    for (const float dx : {-.77f, .77f})
        box(x + dx, y + .21f, z, .13f, .43f, .50f);
}

void worktable(float x, float y, float z, float w, float d) {
    tint(timber);
    box(x, y + .92f, z, w, .14f, d);
    tint(steel);
    for (const float dx : {-1.f, 1.f})
        box(x + dx * (w / 2 - .18f), y + .46f, z, .13f, .86f, d - .30f);
}

void opticsBench(float y) {
    worktable(-4.4f, y, -.4f, 7.4f, 1.55f);
    tint(steel);
    box(-7.3f, y + 1.22f, -.4f, .72f, .46f, .63f);
    glPushMatrix();
    glTranslatef(-4.9f, y + 1.29f, -.4f);
    glRotatef(23.f, 0, 1, 0);
    tint({.37f, .74f, .80f});
    shapes::cylinder(.40f, .56f, 3, true);
    glPopMatrix();
    tint(ivory);
    box(-1.3f, y + 1.46f, -.4f, .08f, .89f, 1.24f);
}

void traceSpectrum(float y) {
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glBegin(GL_LINES);
    glColor3f(.91f, .93f, .99f);
    glVertex3f(-6.92f, y + 1.52f, -.40f);
    glVertex3f(-4.90f, y + 1.52f, -.40f);
    constexpr std::array<Color, 6> spectrum{{{.97f,.24f,.18f},{1,.64f,.18f},{1,.91f,.22f},
                                           {.32f,.92f,.44f},{.28f,.61f,1},{.73f,.39f,.91f}}};
    for (std::size_t i = 0; i < spectrum.size(); ++i) {
        tint(spectrum[i]);
        glVertex3f(-4.57f, y + 1.52f, -.40f);
        glVertex3f(-1.36f, y + 1.52f, -.87f + .18f * i);
    }
    glEnd();
    glPopAttrib();
}

void scope(int index) {
    const float x = scopeXs[index];
    const std::array<Color, 4> colors{ivory, navy, teal, {0.75f, .25f, .19f}};
    const std::array<float, 4> lengths{1.84f, 1.65f, .81f, 1.08f};
    const std::array<float, 4> radii{.17f, .34f, .14f, .19f};
    const std::array<float, 4> elevations{37.f, 48.f, 24.f, 53.f};
    glPushMatrix();
    glTranslatef(x, roof + .025f, orbitersZ);
    tint(steel);
    if (index == 1) {
        box(0, .13f, 0, .96f, .25f, 1.18f);
        for (const float side : {-1.f, 1.f}) box(side * .41f, .71f, 0, .15f, 1.05f, .9f);
    } else {
        for (const float shift : {0.f, 2 * pi / 3, 4 * pi / 3})
            rail({0, 1.18f, 0}, {.58f * std::cos(shift), .08f, .58f * std::sin(shift)}, .105f);
    }
    tint(bronze);
    box(0, 1.22f, 0, .43f, .24f, .37f);
    glTranslatef(0, 1.39f, 0);
    glRotatef(-elevations[index], 1, 0, 0);
    const int barrels = index == 2 ? 2 : 1;
    for (int barrel = 0; barrel < barrels; ++barrel) {
        glPushMatrix();
        const float length = lengths[index], radius = radii[index];
        glTranslatef(barrels == 2 ? .17f * (2 * barrel - 1) : 0.f, 0, -length * .5f);
        glRotatef(90, 1, 0, 0);
        tint(colors[index]);
        shapes::cylinder(radius, length, 12, true);
        glTranslatef(0, length, 0);
        tint(graphite);
        shapes::cylinder(radius * 1.09f, .13f, 12, true);
        glTranslatef(0, .133f, 0);
        tint({.19f,.44f,.56f});
        shapes::disk(radius * .77f, 12);
        glTranslatef(0, -length - .29f, 0);
        tint(graphite);
        shapes::cylinder(radius * .52f, .21f, 8, true);
        glPopMatrix();
    }
    glPopMatrix();
}

void scopeStation(GLuint atlas, int index, bool viewing) {
    const float x = scopeXs[index] + .94f;
    if (!viewing) {
        tint(steel);
        box(x, roof + .76f, 18.45f, .13f, 1.45f, .23f);
        UV label = tile(index, 2);
        // The label occupies the top quarter of this atlas cell.
        label.v0 = label.v1 - (label.v1 - label.v0) * .25f;
        mountedPanel(atlas, {x, roof + 1.53f, 18.45f}, 180, 1.40f, .36f, label);
    } else {
        mountedPanel(atlas, {x, roof + 2.44f, 18.45f}, 180, 1.44f, 1.44f, tile(index, 2));
    }
}

}  // namespace

std::array<glm::vec3, 8> stairWalk(std::size_t level) {
    const float lowerLane = (stairLeft + centerLeft) * .5f;
    const float upperLane = (rightFlightStart(level) + stairRight) * .5f;
    const float landing = (landingBack + back) * .5f;
    const float y = levels[level], top = levels[level + 1], mid = (y + top) * .5f;
    return {{{lowerLane, y, front + 1.4f}, {lowerLane, y, front},
             {lowerLane, mid, back}, {lowerLane, mid, landing},
             {upperLane, mid, landing}, {upperLane, mid, back},
             {upperLane, top, front}, {upperLane, top, front + 1.4f}}};
}

glm::vec3 telescopeVisitorSpot() {
    // Look through the right-hand eyepiece on the twin-barrel refractor.
    return {scopeXs[2] + .17f, roof + .025f, orbitersZ - 1.18f};
}


void drawAccessStructure() {
    for (std::size_t i = 0; i < levels.size(); ++i) {
        tint(i == 3 ? steel : Color{.52f, .56f, .57f});
        slab(i == 3 ? roofRadius : slabRadius, levels[i], floorOpening(i));
    }
    tint(ivory);
    rooftopLobby([](const Block& wall) { wall.draw(); });
    tint(navy);
    box((roofOpening.left + roofOpening.right) / 2, roof + 2.64f, front + .42f, 2.40f, .41f, .26f);
    tint(bronze);
    box((roofOpening.left + roofOpening.right) / 2, roof + 2.50f, front + .56f, 2.29f, .047f, .04f);
    tint(steel);
    Block{-terraceHalf, terraceHalf, terraceBack, terraceFront, roof - .43f, roof + .025f}.draw();
    tint(navy);
    for (const float x : {-8.65f, 8.65f}) {
        box(x, roof / 2, 21.76f, .52f, roof, .55f);
        rail({x, roof - 4.35f, 21.76f}, {x, roof - .41f, 16.03f}, .26f);
    }
    stairGeometry([](const Block& block, bool step) {
        if (step) drawTread(block, block.x0 == stairLeft);
        else {
            tint(steel);
            block.draw();
        }
    });
    for (std::size_t level = 0; level + 1 < levels.size(); ++level) {
        const float y = levels[level], top = levels[level + 1], mid = (y + top) / 2;
        stairSoffit(stairLeft, centerLeft, mid, y);
        stairSoffit(rightFlightStart(level), stairRight, mid, top);
        for (const float x : {stairLeft, centerLeft, rightFlightStart(level), stairRight}) {
            const bool innerFlight = x <= centerLeft;
            const float lo = mid;
            const float hi = innerFlight ? y : top;
            tint(bronze);
            rail({x, lo + 1.06f, back}, {x, hi + 1.06f, front}, .095f);
            tint(navy);
            rail({x, lo + .48f, back}, {x, hi + .48f, front}, .062f);
            tint(timber);
            rail({x, lo - .09f, back}, {x, hi - .09f, front}, .27f);
            for (const float t : {.045f, .36f, .67f, .955f})
                box(x, lo + (hi - lo) * t + .60f, back + (front - back) * t, .085f, .89f, .085f);
        }
    }
    flatGuards(drawFlatGuard);
    tint(steel);
    roofGuards([](const ArcWall& wall) { wall.draw(); });
}

void addAccessColliders(Context& ctx, const PlotLayout& plot) {
    for (std::size_t i = 0; i < levels.size(); ++i)
        deckColliders(ctx, plot, levels[i], i == 3 ? roofRadius : slabRadius, floorOpening(i));
    rooftopLobby([&](const Block& block) { block.collide(ctx, plot); });
    Block{-terraceHalf, terraceHalf, terraceBack, terraceFront, roof - .43f, roof + .025f}.collide(ctx, plot);
    stairGeometry([&](const Block& block, bool) { block.collide(ctx, plot); });
    flatGuards([&](const Block& block) { block.collide(ctx, plot); });
    roofGuards([&](const ArcWall& wall) { wall.addColliders(ctx, plot.observatoryX, plot.observatoryZ); });
    mesh::ArcWall{13.82f, 13.0f, 0.f, roof, roof + 1.9f, 24}
        .addColliders(ctx, plot.observatoryX, plot.observatoryZ);
    for (std::size_t i = 0; i + 1 < levels.size(); ++i) {
        const float y = levels[i], top = levels[i + 1], mid = (y + top) / 2;
        Block{stairRight, stairRight + .09f, back, front, mid, top + .92f}.collide(ctx, plot);
        Block{stairLeft - .09f, stairLeft, back, front, y, mid + .92f}.collide(ctx, plot);
        Block{centerLeft, rightFlightStart(i), back, front, y, top + .92f}.collide(ctx, plot);
    }
    const auto solid = [&](float x, float y, float z, float w, float d, float h) {
        collider(ctx, plot.observatoryX + x, plot.observatoryZ + z, w, d, y + h, y);
    };
    solid(-5.4f, levels[0], 10.1f, 4.4f, 1.36f, 1.18f);
    solid(9.8f, levels[0], -8.42f, 2.45f, 1.75f, 1.18f);
    for (const float x : {-8.65f, 8.65f}) solid(x, 0, 21.76f, .45f, .48f, roof);
    for (const auto& seat : {glm::vec2{0, -10.6f}, glm::vec2{6.5f, -8.5f}})
        solid(seat.x, levels[0], seat.y, 2.12f, .60f, .54f);
    solid(-4.4f, levels[1], -.4f, 7.4f, 1.55f, .99f);
    solid(5.3f, levels[1], -4.8f, 3.4f, 1.3f, .99f);
    for (const float z : {-6.2f, -3.2f, -.2f}) solid(-5.5f, levels[2], z, 3.5f, 1.28f, 1.0f);
    solid(4.5f, levels[2], -5.4f, 4.f, 1.32f, 1.f);
    for (const float x : scopeXs) solid(x, roof + .025f, orbitersZ, 1.04f, 1.34f, 1.30f);
}

Visit::~Visit() {
    if (rooms_) glDeleteLists(rooms_, 4);
}

void Visit::init(Context& ctx) {
    constexpr std::array<const char*, 8> filenames{
        "saturn", "trappist", "andromeda", "whirlpool", "optics", "spectra", "carina", "pillars"};
    const TextureOptions posterOptions{false, true, false};
    for (std::size_t i = 0; i < filenames.size(); ++i)
        exhibitions_[i] = ctx.loadTexture(std::string("assets/observatory/") + filenames[i] + ".jpg", posterOptions);
    signage_ = ctx.loadTexture("assets/observatory/signs.jpg", posterOptions);
    views_ = ctx.loadTexture("assets/observatory/eyepieces.jpg", posterOptions);
    rooms_ = glGenLists(4);
    if (!rooms_) return;
    for (int i = 0; i < 4; ++i) {
        glNewList(rooms_ + i, GL_COMPILE);
        if (i == 3) drawRoof();
        else drawLevel(i);
        glEndList();
    }
}

void Visit::drawLevel(int level) const {
    const float y = levels[level];
    tint(level == 2 ? graphite : navy);
    disk(0, y + .014f, 0, level == 0 ? 6.0f : 8.9f, 40);
    tint(bronze);
    ring(5.78f, 5.85f, y + .021f, 40);
    tint(amber);
    stroke(10.98f, 5.83f, 5.0f, 5.83f, y + .025f, .09f);
    stroke(10.98f, 5.83f, 10.98f, 5.07f, y + .025f, .09f);
    constexpr float signZ = 5.29f;
    const float ceilingBottom = levels[level + 1] - .24f;
    const float signTop = y + 3.37f + .68f;
    tint(bronze);
    for (const float x : {9.82f, 11.98f})
        box(x, (ceilingBottom + signTop) / 2, signZ, .047f, ceilingBottom - signTop, .047f);
    mountedPanel(signage_, {10.90f, y + 3.37f, signZ}, 0, 3.10f, 1.26f, tile(6, 4));
    if (level == 0) {
        tint(amber);
        for (const auto& tip : {glm::vec2{0, 5.28f}, glm::vec2{0, -5.28f},
                                glm::vec2{5.28f, 0}, glm::vec2{-5.28f, 0}})
            stroke(0, 0, tip.x, tip.y, y + .024f, .08f);
        tint(teal);
        ring(2.40f, 2.47f, y + .021f, 32);
        disk(0, y + .030f, 0, .34f, 16);
    }
    const float ceiling = levels[level + 1] - .28f;
    glPushAttrib(GL_ENABLE_BIT | GL_CURRENT_BIT);
    glDisable(GL_LIGHTING);
    glColor3f(.83f, .75f, .59f);
    glBegin(GL_QUADS);
    for (const float x : {-8.7f, -4.4f, 0.f, 4.4f, 8.7f}) {
        glVertex3f(x - .10f, ceiling, -5.95f);
        glVertex3f(x + .10f, ceiling, -5.95f);
        glVertex3f(x + .10f, ceiling, 5.95f);
        glVertex3f(x - .10f, ceiling, 5.95f);
    }
    glEnd();
    glPopAttrib();

    if (level == 0) {
        tint(timber);
        box(-5.4f, y + .55f, 10.1f, 4.3f, 1.10f, 1.23f);
        tint(ivory);
        box(-5.4f, y + 1.11f, 10.1f, 4.4f, .14f, 1.36f);
        tint(navy);
        box(-5.4f, y + .62f, 10.73f, 3.86f, .47f, .09f);
        box(-6.65f, y + 1.43f, 10.18f, .66f, .43f, .14f);
        for (const float x : {-7.44f, -3.36f})
            box(x, y + 2.26f, 9.56f, .14f, 2.32f, .14f);
        tint(amber);
        box(-5.4f, y + .88f, 10.78f, 4.03f, .05f, .04f);
        mountedPanel(signage_, {-5.4f, y + 2.90f, 9.67f}, 0, 3.93f, 1.62f, tile(1, 4));
        mountedPanel(signage_, {0, y + 3.08f, -13.3f}, 0, 4.5f, 1.86f, tile(2, 4));
        for (int i = 0; i < 4; ++i)
            exhibit(exhibitions_[i], y, std::array<float, 4>{312, 265, 221, 130}[i]);
        bench(0, y, -10.6f);
        bench(6.5f, y, -8.5f);
        tint(timber);
        box(9.8f, .61f, -8.42f, 2.20f, 1.0f, 1.22f);
        tint(ivory);
        box(9.8f, 1.16f, -8.42f, 2.45f, .15f, 1.34f);
    } else if (level == 1) {
        mountedPanel(signage_, {0, y + 3.10f, -13.30f}, 0, 4.5f, 1.86f, tile(3, 4));
        exhibit(exhibitions_[4], y, 233.f);
        exhibit(exhibitions_[5], y, 126.f);
        opticsBench(y);
        worktable(5.3f, y, -4.8f, 3.4f, 1.30f);
        for (const float x : {4.61f, 5.95f}) {
            tint(ivory);
            box(x, y + 1.23f, -4.8f, .70f, .44f, .65f);
            tint(teal);
            box(x, y + 1.47f, -4.8f, .79f, .10f, .76f);
        }
        bench(5.3f, y, -2.68f);
        bench(5.3f, y, -.51f);
    } else {
        mountedPanel(signage_, {0, y + 3.10f, -13.30f}, 0, 4.5f, 1.86f, tile(4, 4));
        exhibit(exhibitions_[6], y, 230.f);
        exhibit(exhibitions_[7], y, 126.f);
        for (const float z : {-6.2f, -3.2f, -.2f}) {
            worktable(-5.5f, y, z, 3.5f, 1.28f);
            mountedPanel(exhibitions_[7], {-5.98f, y + 1.65f, z}, 0, .90f, .62f,
                         {.033f, .296f, .347f, .723f});
            mountedPanel(exhibitions_[7], {-4.97f, y + 1.65f, z}, 0, .90f, .62f,
                         {.349f, .296f, .662f, .723f});
            tint(graphite);
            box(-5.48f, y + 1.02f, z + .41f, 1.54f, .045f, .24f);
        }
        worktable(4.5f, y, -5.4f, 4.0f, 1.32f);
        bench(4.5f, y, -3.30f);
    }
}

void Visit::drawRoof() const {
    tint(amber);
    constexpr float walkwayRadius = 16.15f;
    for (int step = 0; step < 9; ++step) {
        const float a = 1.21f - .073f * step, b = a - .073f;
        stroke(walkwayRadius * std::sin(a), walkwayRadius * std::cos(a),
               walkwayRadius * std::sin(b), walkwayRadius * std::cos(b), roof + .038f, .074f);
    }
    stroke(-7.55f, viewerZ - .65f, 7.55f, viewerZ - .65f, roof + .033f, .06f);
    for (int i = 0; i < static_cast<int>(scopeXs.size()); ++i) {
        tint(navy);
        disk(scopeXs[i], roof + .032f, viewerZ, .42f, 20);
        scope(i);
        scopeStation(views_, i, false);
    }
    mountedPanel(signage_, {7.54f, roof + 1.02f, 14.96f}, -45, 2.24f, .93f, tile(5, 4));
}

void Visit::update(const Frame& frame, const PlotLayout& layout) {
    eye_ = frame.cameraPosition - glm::vec3{layout.observatoryX, 0.f, layout.observatoryZ};
    if (selected_ >= 0 &&
        (std::abs(eye_.y - (roof + 1.6f)) > 1.4f ||
         std::hypot(eye_.x - scopeXs[selected_], eye_.z - viewerZ) > 2.0f))
        selected_ = -1;
}

bool Visit::galleryVisible() const {
    return eye_.y < levels[1] &&
        (std::hypot(eye_.x, eye_.z) < PlotLayout::observatoryRadius + 1.f || (std::abs(eye_.x) < 8.0f && eye_.z > 13.f && eye_.z < 24.f));
}

void Visit::draw() const {
    UV fascia = tile(0, 4);
    const float middle = (fascia.v0 + fascia.v1) / 2;
    fascia.v0 = middle - .026f;
    fascia.v1 = middle + .026f;
    mountedPanel(signage_, {0, 3.89f, PlotLayout::observatoryRadius + 1.80f}, 0, 5.40f, .57f, fascia);
    const bool showGallery = galleryVisible();
    const bool showUpperRoom = eye_.y >= levels[1] && eye_.y < roof &&
                               std::hypot(eye_.x, eye_.z) < 22.f;
    if (showGallery || showUpperRoom) {
        const int room = eye_.y >= levels[2] ? 2 : eye_.y >= levels[1] ? 1 : 0;
        if (rooms_) glCallList(rooms_ + room);
        else drawLevel(room);
        if (room == 1 && spectrumOn_) traceSpectrum(levels[1]);
    } else {
        if (rooms_) glCallList(rooms_ + 3);
        else drawRoof();
    }
    if (selected_ >= 0) scopeStation(views_, selected_, true);
}

void Visit::toggleSpectrum() {
    if (eye_.y >= levels[1] && eye_.y < levels[2] &&
        std::hypot(eye_.x + 4.4f, eye_.z + .4f) < 5.0f)
        spectrumOn_ = !spectrumOn_;
}

void Visit::toggleView() {
    if (std::abs(eye_.y - (roof + 1.6f)) > 1.4f) return;
    float nearest = 1.7f;
    for (int i = 0; i < static_cast<int>(scopeXs.size()); ++i) {
        const float distance = std::hypot(eye_.x - scopeXs[i], eye_.z - viewerZ);
        if (distance < nearest) {
            nearest = distance;
            selected_ = selected_ == i ? -1 : i;
            break;  // station activation areas cannot overlap
        }
    }
}

}  // namespace team01::observatory
