#include <citylab/CityLab.h>

#include "common/Colors.h"
#include "common/Drawing.h"
#include "common/Types.h"
#include "scene/Layout.h"

namespace team03 {

using namespace citylab;

class MyZone : public Zone {
public:
    void init(Context& ctx) override {
        layout_ = createLayout(ctx.plot());

        ctx.log("Public library initialized");
    }

    void draw(const Context& ctx) const override { drawGround(); }

private:
    SceneLayout layout_{};

    void drawGround() const {
        glPushMatrix();

        drawing::setColor(colors::Grass);

        glTranslatef(0.0f, 0.01f, 0.0f);

        shapes::plane(layout_.width, layout_.depth);

        glPopMatrix();
    }
};

}  // namespace team03

CITYLAB_REGISTER_ZONE(team03::MyZone);
