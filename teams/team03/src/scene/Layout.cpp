#include "Layout.h"

namespace team03 {

SceneLayout createLayout(const citylab::PlotInfo& plot) {
    SceneLayout layout{};

    layout.width = plot.width;
    layout.depth = plot.depth;

    layout.halfWidth = plot.width / 2.0f;
    layout.halfDepth = plot.depth / 2.0f;

    layout.mainPathWidth = 8.0f;

    layout.mainLibrary = {{0.0f, 0.0f, -0.29f * plot.depth}, {40.0f, 10.0f, 28.0f}};

    layout.readingPavilion = {{-0.2875f * plot.width, 0.0f, 0.10f * plot.depth}, {24.0f, 4.5f, 24.0f}};

    layout.childrenLibrary = {{0.2875f * plot.width, 0.0f, 0.10f * plot.depth}, {24.0f, 5.0f, 24.0f}};

    layout.landmark = {{0.16875f * plot.width, 0.0f, 0.31f * plot.depth}, {6.0f, 5.0f, 4.0f}};

    return layout;
}

}  // namespace team03
