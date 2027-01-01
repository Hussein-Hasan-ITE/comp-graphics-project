#include "zones/zone2/Kitchen.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"

namespace zone2 {
namespace {
constexpr float kBackWall = -19.85f;
}

void Kitchen::init(unsigned int wood) {
    const float z1 = -14.1f, z2 = -13.9f;
    divider_ = {
        {{-9.85f, 0.0f, z1}, {-1.2f, 3.5f, z2}},
        {{-1.2f, 2.6f, z1}, {1.2f, 3.5f, z2}},
        {{1.2f, 0.0f, z1}, {9.85f, 1.1f, z2}},
        {{1.2f, 2.4f, z1}, {9.85f, 3.5f, z2}},
        {{1.2f, 1.1f, z1}, {3.0f, 2.4f, z2}},
        {{8.0f, 1.1f, z1}, {9.85f, 2.4f, z2}},
    };

    const AABB servingWindow = {{3.0f, 1.1f, z1}, {8.0f, 2.4f, z2}};
    const AABB furniture = {{-9.6f, 0.0f, kBackWall}, {6.4f, 2.7f, -18.7f}};
    const AABB chimney = {{4.2f, 2.7f, -19.7f}, {4.8f, 8.5f, -19.1f}};
    solid_ = divider_;
    solid_.push_back(servingWindow);
    solid_.push_back(furniture);
    solid_.push_back(chimney);

    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    drawDivider(wood);
    drawFridge();
    drawCounter();
    drawShelf();
    drawGrill();
    glEndList();
}

void Kitchen::draw() const { glCallList(list_); }

void Kitchen::colliders(std::vector<AABB>& out) const {
    out.insert(out.end(), solid_.begin(), solid_.end());
}

void Kitchen::drawDivider(unsigned int wood) const {
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, wood);
    glColor3f(1.0f, 0.95f, 0.88f);
    for (const AABB& part : divider_) drawWall(part);
    glDisable(GL_TEXTURE_2D);

    glColor3f(0.90f, 0.78f, 0.55f);
    drawBox({{2.8f, 1.1f, -14.45f}, {8.2f, 1.18f, -13.55f}});
}

void Kitchen::drawFridge() const {
    glColor3f(0.80f, 0.86f, 0.90f);
    drawBox({{-9.6f, 0.0f, kBackWall}, {-8.2f, 2.3f, -18.8f}});
    glColor3f(0.30f, 0.34f, 0.38f);
    drawBox({{-9.6f, 1.5f, -18.8f}, {-8.2f, 1.54f, -18.78f}});
    drawBox({{-8.45f, 0.9f, -18.8f}, {-8.37f, 1.4f, -18.7f}});
    drawBox({{-8.45f, 1.65f, -18.8f}, {-8.37f, 2.1f, -18.7f}});
}

void Kitchen::drawCounter() const {
    glColor3f(0.45f, 0.28f, 0.16f);
    drawBox({{-7.8f, 0.0f, kBackWall}, {1.6f, 0.9f, -18.9f}});
    glColor3f(0.85f, 0.85f, 0.82f);
    drawBox({{-7.9f, 0.9f, kBackWall}, {1.7f, 0.97f, -18.8f}});

    for (int i = 0; i < 8; ++i) {
        float x = -7.7f + 1.17f * i;
        glColor3f(0.68f, 0.46f, 0.27f);
        drawBox({{x, 0.1f, -18.9f}, {x + 1.05f, 0.82f, -18.86f}});
        glColor3f(0.85f, 0.70f, 0.25f);
        drawBox({{x + 0.45f, 0.7f, -18.86f}, {x + 0.6f, 0.74f, -18.82f}});
    }

    glColor3f(0.35f, 0.38f, 0.42f);
    drawBox({{-4.2f, 0.97f, -19.55f}, {-2.8f, 0.99f, -18.95f}});
    drawCylinder(-3.5f, 0.97f, -19.65f, 0.04f, 0.4f);
    drawBox({{-3.54f, 1.33f, -19.65f}, {-3.46f, 1.39f, -19.3f}});
}

void Kitchen::drawShelf() const {
    glColor3f(0.72f, 0.54f, 0.34f);
    drawBox({{-7.0f, 1.8f, kBackWall}, {1.0f, 1.86f, -19.4f}});
    for (int i = 0; i < 6; ++i) {
        if (i % 2 == 0) glColor3f(0.85f, 0.20f, 0.15f);
        else            glColor3f(0.95f, 0.80f, 0.20f);
        drawCylinder(-6.0f + 1.2f * i, 1.86f, -19.62f, 0.15f, 0.4f);
    }
}

void Kitchen::drawGrill() const {
    glColor3f(0.55f, 0.58f, 0.62f);
    drawBox({{2.6f, 0.0f, kBackWall}, {6.4f, 0.9f, -18.7f}});
    drawBox({{2.6f, 2.3f, kBackWall}, {6.4f, 2.7f, -18.7f}});
    drawCylinder(4.5f, 2.7f, -19.4f, 0.3f, 5.8f);

    glColor3f(0.28f, 0.28f, 0.30f);
    drawWall({{2.7f, 0.9f, -19.7f}, {6.3f, 0.96f, -18.85f}});

    for (float x : {3.1f, 3.7f, 5.3f, 5.9f}) {
        glColor3f(0.45f, 0.24f, 0.12f);
        drawCylinder(x, 0.96f, -19.25f, 0.2f, 0.06f);
        glColor3f(0.85f, 0.20f, 0.15f);
        drawSphere(x, 0.7f, -18.7f, 0.07f);
    }
}
}
