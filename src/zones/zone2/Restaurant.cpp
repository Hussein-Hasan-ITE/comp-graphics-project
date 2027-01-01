#include "zones/zone2/Restaurant.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"
#include <algorithm>
#include <cmath>

namespace zone2 {
namespace {
constexpr float kPi = 3.14159265f;
constexpr float kSide = 10.0f;
constexpr float kFront = -6.0f;
constexpr float kBack = -20.0f;
constexpr float kMiddle = -13.0f;
constexpr float kWallTop = 3.5f;
constexpr float kRadius = 7.3f;
constexpr float kRoofSide = 10.4f;
constexpr int kPlanks = 18;

float angleAt(int i) { return kPi * i / kPlanks; }
float archY(float a) { return kWallTop + kRadius * std::sin(a); }
float archZ(float a) { return kMiddle + kRadius * std::cos(a); }
}

void Restaurant::init(unsigned int wood) {
    buildWalls();
    buildColliders();

    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    glDisable(GL_LIGHT0);
    drawFloor();
    glEnable(GL_LIGHT0);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, wood);
    glColor3f(1.0f, 0.95f, 0.88f);
    for (const AABB& wall : walls_) drawWall(wall);
    drawRoof();
    glDisable(GL_TEXTURE_2D);
    glEndList();
}

void Restaurant::draw() const { glCallList(list_); }

void Restaurant::drawGlass() const {
    glColor4f(0.60f, 0.85f, 0.95f, 0.25f);
    for (const AABB& window : windows_) drawBox(window);
}

void Restaurant::buildWalls() {
    const float f1 = kFront - 0.15f, f2 = kFront + 0.15f;
    walls_ = {
        {{-10.15f, 0.0f, f1}, {-1.2f, 1.0f, f2}},
        {{1.2f, 0.0f, f1}, {10.15f, 1.0f, f2}},
        {{-10.15f, 2.6f, f1}, {10.15f, kWallTop, f2}},
        {{-10.15f, 1.0f, f1}, {-9.0f, 2.6f, f2}},
        {{-2.8f, 1.0f, f1}, {-1.2f, 2.6f, f2}},
        {{1.2f, 1.0f, f1}, {2.8f, 2.6f, f2}},
        {{9.0f, 1.0f, f1}, {10.15f, 2.6f, f2}},
        {{-10.15f, 0.0f, kBack - 0.15f}, {10.15f, kWallTop, kBack + 0.15f}},
    };
    windows_ = {
        {{-9.0f, 1.0f, kFront - 0.05f}, {-2.8f, 2.6f, kFront + 0.05f}},
        {{2.8f, 1.0f, kFront - 0.05f}, {9.0f, 2.6f, kFront + 0.05f}},
    };
    for (float x : {-kSide, kSide}) {
        const float x1 = x - 0.15f, x2 = x + 0.15f;
        walls_.push_back({{x1, 0.0f, kBack}, {x2, 1.0f, kFront}});
        walls_.push_back({{x1, 2.6f, kBack}, {x2, kWallTop, kFront}});
        walls_.push_back({{x1, 1.0f, kBack}, {x2, 2.6f, -13.0f}});
        walls_.push_back({{x1, 1.0f, -8.0f}, {x2, 2.6f, kFront}});
        windows_.push_back({{x - 0.05f, 1.0f, -13.0f}, {x + 0.05f, 2.6f, -8.0f}});
    }
}

void Restaurant::buildColliders() {
    solid_ = walls_;
    solid_.insert(solid_.end(), windows_.begin(), windows_.end());

    for (int i = 0; i < kPlanks; ++i) {
        float a = angleAt(i), b = angleAt(i + 1);
        solid_.push_back({{-kRoofSide, std::min(archY(a), archY(b)), archZ(b)},
                          {kRoofSide, std::max(archY(a), archY(b)), archZ(a)}});
    }
    for (float x : {-kSide, kSide})
        solid_.push_back({{x - 0.15f, kWallTop, kBack}, {x + 0.15f, kWallTop + kRadius, kFront}});
}

void Restaurant::colliders(std::vector<AABB>& out) const {
    out.insert(out.end(), solid_.begin(), solid_.end());
}

void Restaurant::drawFloor() const {
    const float y = 0.02f, cell = 0.5f;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < 40; ++i)
        for (int j = 0; j < 28; ++j) {
            float x = -kSide + cell * i, z = kBack + cell * j;
            if ((i / 2 + j / 2) % 2 == 0) glColor3f(0.78f, 0.66f, 0.47f);
            else                          glColor3f(0.62f, 0.47f, 0.31f);
            glVertex3f(x, y, z + cell);
            glVertex3f(x + cell, y, z + cell);
            glVertex3f(x + cell, y, z);
            glVertex3f(x, y, z);
        }
    glEnd();
}

void Restaurant::drawRoof() const {
    const int parts = 26;
    const float step = 2 * kRoofSide / parts;

    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_TRUE);
    glBegin(GL_QUADS);
    for (int i = 0; i < kPlanks; ++i) {
        float a = angleAt(i), b = angleAt(i + 1);
        if (i % 2 == 0) glColor3f(0.95f, 0.72f, 0.50f);
        else            glColor3f(0.80f, 0.58f, 0.38f);
        for (int j = 0; j < parts; ++j) {
            float x1 = -kRoofSide + step * j, x2 = x1 + step;
            glNormal3f(0.0f, std::sin(a), std::cos(a));
            glTexCoord2f(0.0f, x1 / 2); glVertex3f(x1, archY(a), archZ(a));
            glTexCoord2f(0.0f, x2 / 2); glVertex3f(x2, archY(a), archZ(a));
            glNormal3f(0.0f, std::sin(b), std::cos(b));
            glTexCoord2f(0.5f, x2 / 2); glVertex3f(x2, archY(b), archZ(b));
            glTexCoord2f(0.5f, x1 / 2); glVertex3f(x1, archY(b), archZ(b));
        }
    }
    glEnd();

    glColor3f(1.0f, 0.95f, 0.88f);
    glNormal3f(-1.0f, 0.0f, 0.0f);
    for (float x : {-kSide, kSide}) {
        glBegin(GL_TRIANGLE_FAN);
        glTexCoord2f(kMiddle / 2, kWallTop / 2);
        glVertex3f(x, kWallTop, kMiddle);
        for (int i = 0; i <= kPlanks; ++i) {
            float y = archY(angleAt(i)), z = archZ(angleAt(i));
            glTexCoord2f(z / 2, y / 2);
            glVertex3f(x, y, z);
        }
        glEnd();
    }
    glLightModeli(GL_LIGHT_MODEL_TWO_SIDE, GL_FALSE);
}
}
