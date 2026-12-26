#include "Visitors.h"

#include "ObservatoryVisit.h"

#include <array>
#include <cmath>

namespace team01 {
namespace {

using mesh::box;
using mesh::Color;
using mesh::tint;

constexpr float roadHeight = .13f;

float yawBetween(const glm::vec3& from, const glm::vec3& to) {
    return std::atan2(to.x - from.x, to.z - from.z);
}

float blendYaw(float from, float to, float weight) {
    return from + std::remainder(to - from, 2 * mesh::pi) * weight;
}

float ease(float x) {
    x = std::clamp(x, 0.f, 1.f);
    return x * x * (3.f - 2.f * x);
}

struct Outfit {
    Color jacket, trousers, skin, hair;
};

constexpr Outfit outfits[] = {
    {{.55f,.26f,.18f}, {.16f,.19f,.24f}, {.65f,.43f,.31f}, {.13f,.08f,.06f}},
    {{.23f,.53f,.52f}, {.12f,.18f,.24f}, {.82f,.62f,.47f}, {.22f,.13f,.11f}},
    {{.74f,.60f,.35f}, {.24f,.27f,.32f}, {.41f,.25f,.19f}, {.08f,.07f,.07f}},
    {{.43f,.28f,.48f}, {.15f,.23f,.28f}, {.75f,.51f,.37f}, {.11f,.08f,.08f}},
    {{.29f,.42f,.61f}, {.30f,.29f,.25f}, {.83f,.65f,.52f}, {.40f,.25f,.13f}},
    {{.56f,.31f,.32f}, {.16f,.23f,.26f}, {.52f,.34f,.23f}, {.13f,.09f,.07f}},
    {{.36f,.51f,.34f}, {.23f,.25f,.29f}, {.70f,.47f,.31f}, {.17f,.11f,.09f}},
    {{.67f,.46f,.28f}, {.24f,.23f,.32f}, {.77f,.56f,.43f}, {.30f,.24f,.20f}},
};

void head(const Outfit& outfit, float pitch) {
    constexpr std::array<glm::vec2, 6> sides{
        glm::vec2{-.13f,.08f}, {-.07f,.133f}, {.07f,.133f},
        {.13f,.08f}, {.10f,-.105f}, {-.10f,-.105f}};
    glPushMatrix();
    glTranslatef(0, .49f, .02f);
    glRotatef(pitch, 1, 0, 0);
    glBegin(GL_QUADS);
    for (std::size_t i = 0; i < sides.size(); ++i) {
        const auto a = sides[i], b = sides[(i + 1) % sides.size()];
        const auto n = glm::normalize(glm::vec2{a.y - b.y, b.x - a.x});
        glNormal3f(n.x, 0, n.y);
        tint(i >= 3 ? outfit.hair : outfit.skin);
        glVertex3f(a.x * .82f, .005f, a.y * .83f);
        glVertex3f(b.x * .82f, .005f, b.y * .83f);
        glVertex3f(b.x, .185f, b.y);
        glVertex3f(a.x, .185f, a.y);
        tint(outfit.hair);
        glNormal3f(n.x, .75f, n.y);
        glVertex3f(a.x, .185f, a.y);
        glVertex3f(b.x, .185f, b.y);
        glVertex3f(b.x * .72f, .265f, b.y * .72f);
        glVertex3f(a.x * .72f, .265f, a.y * .72f);
    }
    glEnd();
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0, 1, 0);
    glVertex3f(0, .265f, 0);
    for (std::size_t i = 0; i <= sides.size(); ++i) {
        const auto a = sides[i % sides.size()];
        glVertex3f(a.x * .72f, .265f, a.y * .72f);
    }
    glEnd();
    glPopMatrix();
}

void legSection(float x, glm::vec2 a, glm::vec2 b, float width, float depth) {
    const auto mid = (a + b) * .5f;
    const auto delta = b - a;
    glPushMatrix();
    glTranslatef(x, mid.y, mid.x);
    glRotatef(std::atan2(delta.x, delta.y) * 180.f / mesh::pi, 1, 0, 0);
    box(0, 0, 0, width, glm::length(delta) + .022f, depth);
    glPopMatrix();
}

void drawPerson(glm::vec3 feet, float yaw, float size, const Outfit& outfit,
                float gait, float cycle, float pitch, float lean, bool stairs) {
    const float swing = std::cos(2.f * mesh::pi * cycle) * gait;
    const float hips = .89f - .059f * std::abs(swing) - .22f * lean;
    glPushMatrix();
    glTranslatef(feet.x, feet.y, feet.z);
    glRotatef(yaw * 180.f / mesh::pi, 0, 1, 0);
    glScalef(size, size, size);

    constexpr float sectionLength = .416f;
    for (const float side : {-1.f, 1.f}) {
        const float phase = cycle + (side < 0.f ? .5f : 0.f);
        const float step = phase - std::floor(phase);
        // The support foot sweeps backwards at a steady speed while the other clears the floor.
        const float stride = (stairs ? .27f : .315f) * gait;
        const float forward = step < .5f ? stride * (1.f - 4.f * step)
                                          : stride * (2.f * ease(2.f * step - 1.f) - 1.f);
        const float lift = step < .5f ? 0.f : std::sin((step - .5f) * 2.f * mesh::pi) *
                                              (stairs ? .145f : .115f) * gait;
        const glm::vec2 ankle{forward, .095f + lift};
        const glm::vec2 hip{-.07f * lean, hips};
        const auto axis = ankle - hip;
        const float bend = std::sqrt(std::max(0.f, sectionLength * sectionLength -
                                                    glm::dot(axis, axis) * .25f));
        const auto knee = (ankle + hip) * .5f + bend * glm::normalize(glm::vec2{-axis.y, axis.x});
        const float x = side * .095f;
        tint(outfit.trousers);
        legSection(x, hip, knee, .159f, .175f);
        legSection(x, knee, ankle, .148f, .155f);
        tint({.11f,.12f,.14f});
        box(x, .067f + lift, forward + .047f, .160f, .13f, .252f);
    }
    glTranslatef(0, hips, -.07f * lean);
    glRotatef(-43.f * lean + 4.f * gait, 1, 0, 0);
    tint(outfit.jacket);
    box(0, .24f, 0, .385f, .52f, .255f);
    for (const float side : {-1.f, 1.f}) {
        glPushMatrix();
        glTranslatef(side * .228f, .405f, 0);
        glRotatef(-25.f * side * swing - 42.f * lean, 1, 0, 0);
        tint(outfit.jacket);
        box(0, -.215f, 0, .117f, .45f, .137f);
        tint(outfit.skin);
        box(0, -.475f, .015f, .095f, .10f, .109f);
        glPopMatrix();
    }
    head(outfit, pitch + 41.f * lean);
    glPopMatrix();
}

}  // namespace

void Visitors::init(const PlotLayout& l) {
    routes_.clear();
    people_.clear();
    reset();
    const auto outside = [](float x, float z, float wait = 0, float yaw = 0) {
        return Stop{{x, roadHeight, z}, Area::Outside, wait, yaw};
    };
    const auto obs = [&](float x, float y, float z, float wait = 0, float yaw = 0,
                         Area area = Area::Observatory, Activity activity = Activity::Browse) {
        return Stop{{l.observatoryX + x, y, l.observatoryZ + z}, area, wait, yaw, activity};
    };
    const auto planet = [&](float x, float z, float wait = 0, float yaw = 0,
                            Activity activity = Activity::Browse) {
        return Stop{{l.planetariumX + x, planetariumAisleHeight(z), l.planetariumZ + z},
                    z <= 16.f ? Area::Planetarium : Area::Outside, wait, yaw, activity};
    };
    const auto addRoute = [&](std::vector<Stop> stops, float speed, bool returnAlongPath) {
        if (returnAlongPath) {
            for (std::size_t i = stops.size() - 2; i > 0; --i) {
                auto returning = stops[i];
                returning.pause = 0;
                stops.push_back(returning);
            }
        }
        Route route{std::move(stops), {}, {}, 0};
        float cycles = 0;
        for (std::size_t i = 0; i < route.stops.size(); ++i) {
            const auto& from = route.stops[i];
            const auto& to = route.stops[(i + 1) % route.stops.size()];
            const bool stairs = std::abs(to.feet.y - from.feet.y) > 2.f;
            route.arrival.push_back(route.duration);
            route.strides.push_back(cycles);
            const float distance = glm::distance(from.feet, to.feet);
            route.duration += from.pause + distance / (speed * (stairs ? .73f : 1.f));
            cycles += distance / (stairs ? 1.17f : 1.26f);
        }
        // End on the same gait phase with which the loop began.
        route.strides.push_back(cycles);
        const float scale = std::round(cycles) / cycles;
        for (auto& cycle : route.strides) cycle *= scale;
        routes_.push_back(std::move(route));
    };
    const auto here = [&](std::size_t stop, float seconds, float size) {
        const auto index = routes_.size() - 1;
        people_.push_back({index, routes_[index].arrival[stop] + seconds, size});
    };

    const float junction = PlotLayout::junctionZ;
    addRoute({outside(-1.6f, l.halfDepth - 3.f), outside(-1.6f, junction),
              outside(-8.2f, junction), outside(-8.2f, l.sundialZ, 5.f, -1.57f),
              outside(-8.5f, l.halfDepth - 14.5f, 7.f, -1.57f),
              outside(-8.5f, l.halfDepth - 7.f), outside(-1.6f, l.halfDepth - 7.f)}, 1.25f, false);
    here(4, 2.f, 1.f);

    addRoute({outside(1.7f, l.halfDepth - 5.f), outside(1.7f, junction),
              outside(l.courtX, junction + 1.f), outside(l.courtX, l.courtZ - 3.f),
              outside(l.courtX, l.courtZ + 3.f, 6.f, 0.0f)}, 1.42f, true);
    here(2, 1.2f, .95f);

    addRoute({outside(1.7f, junction - 2.f), outside(1.7f, l.pavilionZ + 5.7f),
              outside(.5f, l.pavilionZ, 7.f, 3.14f), outside(1.7f, l.pavilionZ - 5.8f),
              outside(-15.5f, l.pavilionZ - 5.8f),
              {{-16.f, .13f, l.pavilionZ - 1.1f}, Area::Outside, 8.f, .49f, Activity::Telescope},
              outside(-15.5f, l.pavilionZ - 5.8f), outside(.4f, l.pavilionZ - 5.8f),
              outside(.5f, l.pavilionZ - 2.f), outside(.5f, junction - 2.f)}, 1.32f, false);
    here(2, 2.f, 1.02f);

    const auto& floor = observatory::levels;
    std::vector<Stop> tour{outside(l.observatoryX, junction - 3.f), obs(0, .10f, 21.f),
                           obs(0, floor[0], 14.2f), obs(-4.9f, floor[0], 12.35f, 5.f, 3.14f),
                           obs(0, floor[0], 12.35f), obs(7.5f, floor[0], 8.3f)};
    const std::size_t firstStair = tour.size();
    const std::array<Stop, 3> exhibits{
        obs(-12.4f, floor[0], -.85f, 8.f, -1.66f),
        obs(-4.4f, floor[1], 1.45f, 10.f, 3.14f),
        obs(-2.8f, floor[2], -3.2f, 8.f, -1.57f),
    };
    for (std::size_t level = 0; level < 3; ++level) {
        for (const auto& p : observatory::stairWalk(level))
            tour.push_back(obs(p.x, p.y, p.z, 0, 0, p.y >= floor.back() ? Area::Roof : Area::Observatory));
        const auto next = level + 1;
        if (next < 3) {
            // These waypoints follow the front gallery before optionally visiting its exhibit.
            tour.push_back(obs(7.4f, floor[next], 7.1f));
            tour.push_back(obs(-1.6f, floor[next], 7.1f));
            if (next == 1) {
                tour.push_back(exhibits[1]);
            } else {
                tour.push_back(obs(-2.8f, floor[next], 2.0f));
                tour.push_back(exhibits[2]);
                tour.push_back(obs(-2.36f, floor[next], 2.0f));
            }
            tour.push_back(obs(-.45f, floor[next], 8.f));
            tour.push_back(obs(7.4f, floor[next], 8.f));
        }
    }
    const float top = floor.back();
    const auto onRoof = [&](float x, float z) { return obs(x, top, z, 0, 0, Area::Roof); };
    for (const glm::vec2 p : {glm::vec2{14.48f,7.88f}, {12.60f,10.48f}, {10.50f,12.58f},
                             {8.16f,14.18f}, {7.64f,15.82f}, {5.4f,17.4f}})
        tour.push_back(onRoof(p.x, p.y));
    const auto scope = observatory::telescopeVisitorSpot();
    tour.push_back(obs(scope.x, scope.y, 17.45f, 0, 0, Area::Roof));
    tour.push_back(obs(scope.x, scope.y, scope.z, 15.f, 0, Area::Roof, Activity::Telescope));
    const auto eyepiece = tour.size() - 1;
    addRoute(std::move(tour), 1.28f, true);
    here(firstStair + 1, 2.f, 1.02f);
    here(eyepiece, 10.2f, .98f);

    addRoute({outside(l.observatoryX - .85f, junction - 1.f), obs(-.85f, .10f, 21.f),
              obs(-.85f, floor[0], 14.f), obs(-2.2f, floor[0], 6.6f), exhibits[0]}, 1.16f, true);
    here(2, 1.2f, .91f);

    for (const float side : {-1.f, 1.f}) {
        const float aisle = side * .77f;
        const float counter = side < 0.f ? -4.5f : 4.5f;
        addRoute({outside(l.planetariumX + aisle, junction - side),
                  planet(aisle, 17.f), planet(aisle, 14.7f),
                  planet(counter, 14.2f, 6.f, 3.14f), planet(aisle, 14.15f),
                  planet(aisle, 10.f), planet(aisle, 2.40f),
                  planet(aisle, side < 0.f ? -3.35f : .45f, 12.f, 3.14f, Activity::LookUp)},
                 side < 0.f ? 1.20f : 1.37f, true);
        here(side < 0.f ? 7 : 2, 2.2f, side < 0.f ? .96f : 1.04f);
    }
}

void Visitors::draw(const PlotLayout& l, const glm::vec3& eye) const {
    const glm::vec3 obsEye = eye - glm::vec3(l.observatoryX, 0, l.observatoryZ);
    const glm::vec3 planetEye = eye - glm::vec3(l.planetariumX, 0, l.planetariumZ);
    const bool nearObservatory = std::hypot(obsEye.x, obsEye.z) < 23.f;
    const bool nearPlanetarium = std::abs(planetEye.x) < 17.f && planetEye.z < 24.f;
    for (std::size_t i = 0; i < people_.size(); ++i) {
        const auto& person = people_[i];
        const auto& route = routes_[person.route];
        const auto time = static_cast<float>(std::fmod(elapsed_ + person.offset, route.duration));
        const auto stop = static_cast<std::size_t>(
            std::upper_bound(route.arrival.begin(), route.arrival.end(), time) - route.arrival.begin() - 1);
        const auto& from = route.stops[stop];
        const auto& to = route.stops[(stop + 1) % route.stops.size()];
        const auto& before = route.stops[(stop + route.stops.size() - 1) % route.stops.size()];
        const auto& after = route.stops[(stop + 2) % route.stops.size()];
        const float clock = time - route.arrival[stop];
        const float end = stop + 1 < route.arrival.size() ? route.arrival[stop + 1] : route.duration;
        const float travel = end - route.arrival[stop] - from.pause;
        const float t = std::clamp((clock - from.pause) / travel, 0.f, 1.f);
        glm::vec3 feet = glm::mix(from.feet, to.feet, t);
        auto area = t < .5f ? from.area : to.area;
        if (feet.y < PlotLayout::observatoryRoofY - .1f && area == Area::Roof)
            area = Area::Observatory;
        if (glm::distance(feet, eye) > 89.f ||
            (area == Area::Observatory && (!nearObservatory || std::abs(feet.y - eye.y) > 7.f)) ||
            (area == Area::Planetarium && !nearPlanetarium) ||
            (area == Area::Roof && nearObservatory && eye.y < PlotLayout::observatoryRoofY - .1f))
            continue;

        const float rise = to.feet.y - from.feet.y;
        const bool stairs = std::abs(rise) > 2.f;
        if (stairs) {
            // A short transfer at each riser plants the visitor at the tread elevation.
            const float up = rise > 0 ? t : 1.f - t;
            const float step = up * observatory::stairTreads;
            feet.y = std::min(from.feet.y, to.feet.y) + std::abs(rise) *
                (std::floor(step) + ease(3.2f * (step - std::floor(step)))) / observatory::stairTreads;
        }
        if (area == Area::Planetarium)
            feet.y = planetariumAisleHeight(feet.z - l.planetariumZ);

        const float yaw = yawBetween(from.feet, to.feet);
        const float entering = yawBetween(before.feet, from.feet);
        const float leaving = yawBetween(to.feet, after.feet);
        const bool waiting = clock < from.pause;
        const float softTurn = std::min(.28f, .45f / travel);
        float heading = yaw;
        float lean = 0;
        float pitch = 0;
        float gait = 1.f;
        if (waiting) {
            const float settle = ease(clock / .75f);
            const float depart = ease((from.pause - clock) / .75f);
            heading = blendYaw(entering, from.facing, settle);
            heading = blendYaw(heading, yaw, 1.f - depart);
            const float attention = settle * depart;
            lean = from.activity == Activity::Telescope ? attention : 0.f;
            pitch = from.activity == Activity::LookUp ? -39.f * attention : 0.f;
            pitch += attention * 2.0f * std::sin(time * .65f + i);
            gait = 0.f;
        } else {
            if (t < softTurn && from.pause == 0.f)
                heading = blendYaw(entering, yaw, .5f + .5f * ease(t / softTurn));
            if (t > 1.f - softTurn && to.pause == 0.f)
                heading = blendYaw(yaw, leaving, .5f * ease(1.f - (1.f - t) / softTurn));
            gait = std::min(from.pause > 0 ? ease(t / softTurn) : 1.f,
                            to.pause > 0 ? ease((1.f - t) / softTurn) : 1.f);
        }
        const float cycle = glm::mix(route.strides[stop], route.strides[stop + 1], t) + .39f * i;
        drawPerson(feet, heading, person.size, outfits[i], gait, cycle, pitch, lean, stairs);
    }
}

}  // namespace team01
