#include "Plot.h"
#include "ObservatoryVisit.h"
#include "Flight.h"
#include "CampusGeometry.h"

#include <cmath>

namespace team01 {
namespace {

using namespace citylab;

constexpr float buildingRadius = PlotLayout::observatoryRadius;
constexpr float roofY = PlotLayout::observatoryRoofY;
constexpr float domeBase = roofY + 0.85f;
constexpr float telescopePivotY = domeBase + 6.35f;
constexpr float pi = 3.14159265358979323846f;

void boxAt(float x, float y, float z, float width, float height, float depth) {
    glPushMatrix();
    glTranslatef(x, y, z);
    shapes::box(width, height, depth);
    glPopMatrix();
}

template<class Emit>
void facadeWalls(const Emit& emit) {
    emit(observatory::wallSpan(0.135f, observatory::accessStart, 14.92f, 15.65f, 0.0f, 16.5f, 7));
    emit(observatory::wallSpan(observatory::accessEnd, 2 * pi - 0.135f,
                               14.92f, 15.65f, 0.0f, 16.5f, 31));
    for (std::size_t floor = 0; floor + 1 < observatory::levels.size(); ++floor) {
        const float headerBottom = observatory::levels[floor] + 3.15f;
        const float headerTop = std::min(observatory::levels[floor + 1], 16.5f);
        emit(observatory::wallSpan(observatory::accessStart, observatory::accessEnd,
                                   14.92f, 15.65f, headerBottom, headerTop, 2));
    }
}

void drawWindow() {
    glColor3f(0.14f, 0.21f, 0.29f);
    shapes::box(2.6f, 2.05f, 0.42f);
    const auto face = [](float halfWidth, float z) {
        glVertex3f(-halfWidth, -.89f, z);
        glVertex3f( halfWidth, -.89f, z);
        glVertex3f( halfWidth,  .89f, z);
        glVertex3f(-halfWidth,  .89f, z);
    };
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glColor3f(.28f, .55f, .68f);
    face(1.16f, .214f);
    glColor3f(.73f, .82f, .85f);
    face(.045f, .222f);
    glEnd();
}

void drawWindowRing(float y, float firstAngle, int count) {
    glPushMatrix();
    glTranslatef(0.0f, y, 0.0f);
    for (int window = 0; window < count; ++window) {
        const float angle = firstAngle + window * (360.0f / count);
        if (angle > 54.0f && angle < 85.0f) continue;
        glPushMatrix();
        glRotatef(angle, 0.0f, 1.0f, 0.0f);
        glTranslatef(0.0f, 0.0f, buildingRadius - 0.37f);
        drawWindow();
        glPopMatrix();
    }
    glPopMatrix();
}

void drawEntrance() {
    constexpr float porch = PlotLayout::entranceDepth;
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, buildingRadius);
    glColor3f(0.55f, 0.60f, 0.64f);
    boxAt(0.0f, 0.12f, (porch - 0.65f) * 0.5f, 5.8f, 0.24f, porch + 0.65f);
    mesh::tint(mesh::navy);
    for (const float side : {-1.0f, 1.0f}) {
        boxAt(side * 2.45f, 1.78f, -0.02f, 0.54f, 3.32f, 0.73f);
    }
    boxAt(0.0f, 3.62f, 0.45f, 5.8f, 0.44f, 2.6f);
    mesh::tint(mesh::bronze);
    boxAt(0.0f, 3.66f, 1.77f, 5.62f, 0.075f, 0.08f);

    constexpr float hingeX = -0.84f;
    glPushMatrix();
    glTranslatef(-0.88f, 1.6f, -0.10f);
    glTranslatef(hingeX, 0.0f, 0.0f);   // T(p)
    glRotatef(-82.0f, 0.0f, 1.0f, 0.0f);  // R
    glTranslatef(-hingeX, 0.0f, 0.0f);  // T(-p)
    mesh::tint(mesh::navy);
    shapes::box(1.68f, 2.72f, 0.14f);
    mesh::tint(mesh::teal);
    boxAt(0.0f, 0.23f, 0.079f, 1.40f, 1.94f, 0.04f);
    mesh::tint(mesh::bronze);
    boxAt(0.62f, -0.29f, 0.11f, 0.09f, 0.24f, 0.13f);
    glPopMatrix();
    glPopMatrix();
}

void drawBuilding() {
    glColor3f(0.83f, 0.88f, 0.91f);
    facadeWalls([](const auto& wall) { wall.draw(); });
    boxAt(0.0f, 9.91f, 15.43f, 4.26f, 13.18f, 0.39f);
    mesh::ArcWall{15.80f, 14.92f, 0.0f, 16.50f, 17.12f, 40}.draw();

    for (const float level : {observatory::levels[1], observatory::levels[2]}) {
        mesh::tint(mesh::navy);
        observatory::wallSpan(0.135f, observatory::accessStart, 15.60f, 15.91f,
                              level - 0.34f, level - 0.14f, 7).draw();
        observatory::wallSpan(observatory::accessEnd, 2 * pi - 0.135f, 15.60f, 15.91f,
                              level - 0.34f, level - 0.14f, 31).draw();
    }
    drawWindowRing(2.23f, 15.0f, 12);
    drawWindowRing(8.02f, 15.0f, 12);
    drawWindowRing(13.71f, 15.0f, 12);
    drawEntrance();
    observatory::drawAccessStructure();
}

constexpr float domeRadius = 13.55f;
constexpr float domeHeight = 11.55f;
constexpr float shellInner = 0.965f;

void domeVertex(float across, float along, float shell, float normalSign) {
    const float x = std::sin(across);
    const float y = std::cos(across) * std::sin(along);
    const float z = std::cos(across) * std::cos(along);
    glNormal3f(normalSign * x / domeRadius, normalSign * y / domeHeight,
               normalSign * z / domeRadius);
    glVertex3f(shell * domeRadius * x, shell * domeHeight * y, shell * domeRadius * z);
}

void drawDomePanel(float left, float right, int firstRow, int columns, bool shutter) {
    constexpr int rows = 24;
    constexpr float rowStep = pi / rows;
    for (int column = 0; column < columns; ++column) {
        const float a = left + (right-left)*column/columns;
        const float b = left + (right-left)*(column+1)/columns;
        const float shade = column % 4 == 0 ? 0.09f : 0.0f;
        // Adjacent faces share their latitude edge on both skins.
        glColor3f(.87f-shade,.92f-shade,.96f-shade);
        glBegin(GL_QUAD_STRIP);
        for (int row=firstRow;row<=rows;++row) {
            domeVertex(a,row*rowStep,1,1);
            domeVertex(b,row*rowStep,1,1);
        }
        glEnd();
        glColor3f(.21f,.27f,.34f);
        glBegin(GL_QUAD_STRIP);
        for (int row=firstRow;row<=rows;++row) {
            domeVertex(b,row*rowStep,shellInner,-1);
            domeVertex(a,row*rowStep,shellInner,-1);
        }
        glEnd();
        glBegin(GL_QUADS);
        for (const float edge : {firstRow * rowStep, pi}) {
            // The rear shutter edge is shared with the adjacent panels.
            glColor3f(shutter && edge < pi ? 0.35f : 0.49f, 0.59f, 0.67f);
            domeVertex(a, edge, 1.0f, 1.0f);
            domeVertex(b, edge, 1.0f, 1.0f);
            domeVertex(b, edge, shellInner, 1.0f);
            domeVertex(a, edge, shellInner, 1.0f);
        }
        glEnd();
    }

}

void drawSlitRail(float across, int slitRows) {
    constexpr float rowStep = pi / 24.0f;
    const float outside = across + std::copysign(0.019f, across);
    glBegin(GL_QUADS);
    for (int row = 0; row < slitRows; ++row) {
        const float near = row * rowStep;
        const float far = (row + 1) * rowStep;
        glColor3f(0.23f, 0.36f, 0.46f);
        domeVertex(across, near, shellInner, 1.0f);
        domeVertex(across, far, shellInner, 1.0f);
        domeVertex(across, far, 1.01f, 1.0f);
        domeVertex(across, near, 1.01f, 1.0f);
        glColor3f(0.43f, 0.72f, 0.77f);
        domeVertex(across, near, 1.01f, 1.0f);
        domeVertex(across, far, 1.01f, 1.0f);
        domeVertex(outside, far, 1.01f, 1.0f);
        domeVertex(outside, near, 1.01f, 1.0f);
    }
    glEnd();
}

void drawDome() {
    constexpr float slitEdge = 0.32f;
    constexpr int slitRows = 17;

    glColor3f(0.25f, 0.33f, 0.43f);
    mesh::ArcWall{domeRadius + 0.20f, 12.98f, 0.0f, roofY - 0.02f, roofY + 0.52f, 48}.draw();
    glColor3f(0.67f, 0.78f, 0.82f);
    mesh::ArcWall{domeRadius + 0.10f, 12.98f, 0.0f, roofY + 0.52f, domeBase, 48}.draw();

    glPushMatrix();
    glTranslatef(0.0f, domeBase, 0.0f);
    drawDomePanel(-0.5f * pi, -slitEdge, 0, 10, false);
    drawDomePanel(slitEdge, 0.5f * pi, 0, 10, false);
    drawDomePanel(-slitEdge, slitEdge, slitRows, 6, true);
    drawSlitRail(-slitEdge, slitRows);
    drawSlitRail(slitEdge, slitRows);
    glPopMatrix();
}

void drawTelescopeMount() {
    glPushMatrix();
    glTranslatef(0.0f, telescopePivotY - 4.2f, 0.0f);
    glColor3f(0.18f, 0.24f, 0.33f);
    shapes::cylinder(2.95f, 2.1f, 32);
    glColor3f(0.77f, 0.64f, 0.44f);
    glTranslatef(0.0f, 2.1f, 0.0f);
    shapes::cylinder(2.45f, 0.34f, 32);
    glPopMatrix();

    glColor3f(0.22f, 0.29f, 0.39f);
    for (const float side : {-1.0f, 1.0f}) {
        boxAt(side * 2.55f, telescopePivotY - 0.95f, 0.0f, 0.72f, 2.15f, 1.35f);
        glPushMatrix();
        glTranslatef(side * 2.89f, telescopePivotY, 0.0f);
        glRotatef(-side * 90.0f, 0.0f, 0.0f, 1.0f);
        glColor3f(0.86f, 0.68f, 0.39f);
        shapes::cylinder(0.58f, 0.32f, 20);
        glColor3f(0.22f, 0.29f, 0.39f);
        glPopMatrix();
    }
}

// One formed shutter leaf, reused on the opposite side of the slit.
void drawShutterLeaf() {
    constexpr int ribs = 12;
    constexpr float end = 17.f*pi/24.f;
    glBegin(GL_QUADS);
    for(int i=0;i<ribs;++i) {
        const float a=end*i/ribs, b=end*(i+1)/ribs;
        glColor3f(.71f,.81f,.86f);
        domeVertex(0,a,1.04f,1); domeVertex(.32f,a,1.04f,1);
        domeVertex(.32f,b,1.04f,1); domeVertex(0,b,1.04f,1);
        glColor3f(.16f,.23f,.29f);
        domeVertex(0,b,1.017f,-1); domeVertex(.32f,b,1.017f,-1);
        domeVertex(.32f,a,1.017f,-1); domeVertex(0,a,1.017f,-1);
        mesh::tint(mesh::bronze);
        domeVertex(0,a,1.017f,1); domeVertex(0,a,1.045f,1);
        domeVertex(0,b,1.045f,1); domeVertex(0,b,1.017f,1);
    }
    glEnd();
}

void drawOpticalTube() {
    // The tube's local +y axis points toward the objective lens.
    glColor3f(0.87f, 0.86f, 0.79f);
    glPushMatrix();
    glTranslatef(0.0f, -5.6f, 0.0f);
    shapes::cylinder(1.84f, 8.20f, 28);
    glPopMatrix();

    for (const float position : {-5.9f, -2.4f, 1.7f}) {
        glPushMatrix();
        glTranslatef(0.0f, position, 0.0f);
        glColor3f(0.22f, 0.30f, 0.41f);
        shapes::cylinder(1.96f, 0.58f, 28);
        glColor3f(0.82f, 0.66f, 0.41f);
        glTranslatef(0.0f, 0.39f, 0.0f);
        shapes::cylinder(1.99f, 0.09f, 28);
        glPopMatrix();
    }

    glPushMatrix();
    glTranslatef(0.0f, -7.4f, 0.0f);
    glColor3f(0.28f, 0.34f, 0.43f);
    shapes::cylinder(0.79f, 1.6f, 28);
    glColor3f(0.75f, 0.62f, 0.41f);
    shapes::cylinder(1.06f, 0.32f, 28);
    glPopMatrix();

}

void drawObjectiveSleeve() {
    glColor3f(.66f,.74f,.79f);
    glPushMatrix();
    glTranslatef(0,2.4f,0);
    shapes::cylinder(1.55f,9.45f,24,false);
    glPopMatrix();
    glPushMatrix();
    glTranslatef(0.0f, 11.82f, 0.0f);
    glColor3f(0.19f, 0.26f, 0.36f);
    shapes::cylinder(2.22f, 1.58f, 32, false);
    glColor3f(0.07f, 0.16f, 0.25f);
    shapes::cylinder(2.08f, 1.58f, 32, false);

    glTranslatef(0.0f, 0.20f, 0.0f);
    glColor3f(0.10f, 0.38f, 0.60f);
    shapes::disk(2.09f, 48);
    glTranslatef(0.0f, 0.012f, 0.0f);
    glColor3f(0.18f, 0.54f, 0.69f);
    shapes::disk(1.59f, 48);
    glTranslatef(0.0f, 1.368f, 0.0f);
    glColor3f(0.82f, 0.67f, 0.42f);
    shapes::torus(2.15f, 0.13f, 32, 6);
    glPopMatrix();
}

}  // namespace

void addObservatoryColliders(citylab::Context& ctx, const PlotLayout& layout) {
    const float x = layout.observatoryX, z = layout.observatoryZ;
    facadeWalls([&](const auto& wall) { wall.addColliders(ctx, x, z); });
    mesh::collider(ctx, x, z + 15.43f, 4.26f, 0.39f, 16.50f, 3.32f);
    mesh::collider(ctx, x - 1.60f, z + buildingRadius + 0.71f, 0.35f, 1.65f, 2.96f);
    observatory::addAccessColliders(ctx, layout);
}

void drawObservatory() { drawBuilding(); }

void drawTrackingPart(int part) {
    if(part==0) drawDome();
    if(part==1) drawTelescopeMount();
    if(part==2) drawOpticalTube();
    if(part==3) drawShutterLeaf();
    if(part==4) drawObjectiveSleeve();
}

void drawTracking(float time,float shutter,GLuint cache) {
    const float sweep=.5f-.5f*std::cos(time*2*pi/24);
    // The dome slit and the telescope use the same heading.
    glPushMatrix();
    const float opening=shutter/58.f;
    const float deployed=eased((opening-.55f)/.45f);
    glRotatef(-35.0f+50*sweep*deployed, 0.0f, 1.0f, 0.0f);
    auto part=[&](int i) {
        if(cache) glCallList(cache+i);
        else drawTrackingPart(i);
    };
    part(0);
    const float doorTravel=4.55f*eased(opening/.55f);
    for(float side : {-1.f,1.f}) {
        glPushMatrix();
        glTranslatef(side*doorTravel,domeBase,0);
        // Reflection across x; preserve the winding used by face culling.
        glPushAttrib(GL_POLYGON_BIT);
        if(side<0) {glScalef(-1,1,1); glFrontFace(GL_CW);}
        part(3);
        glPopAttrib();
        glPopMatrix();
    }
    part(1);
    glPushMatrix();
    glTranslatef(0,telescopePivotY,0);
    glRotatef(glm::mix(73.f,40+32*sweep,deployed),1,0,0);
    glScalef(1.28f,1.32f,1.28f);
    part(2);
    glTranslatef(0,-9.4f*(1-deployed),0);
    part(4);
    glPopMatrix();
    // Outer vent above the rim, hinged along the bottom edge.
    glTranslatef(6.7f,domeBase+.4f,11.9f);
    glRotatef(30,0,1,0);
    glRotatef(shutter,1,0,0);
    mesh::tint(mesh::bronze);
    boxAt(0,.65f,0,2.1f,1.3f,.11f);
    glPopMatrix();
}

}  // namespace team01
