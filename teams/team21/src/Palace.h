#pragma once

#include <citylab/CityLab.h>

namespace team21 {

void drawPalace(bool night);
void drawStoneOpening(float x, float y, float z, float yaw,
                      float width, float height, bool doorway = false);
void enableNightLights();
void addPalaceColliders(citylab::Context& ctx);

}  // namespace team21
