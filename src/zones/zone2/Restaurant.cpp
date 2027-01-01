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

void Restaurant::init() {
    buildWalls();
    buildColliders();

    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    drawFloor();
    glColor3f(0.55f, 0.36f, 0.20f);
    for (const AABB& wall : walls_) drawBox(wall);
    drawRoof();
    glEndList();
}

void Restaurant::draw() const { glCallList(list_); }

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
    const float y = 0.02f;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int x = -10; x < 10; ++x)
        for (int z = -20; z < -6; ++z) {
            if ((x + z) % 2 == 0) glColor3f(0.78f, 0.66f, 0.47f);
            else                  glColor3f(0.62f, 0.47f, 0.31f);
            glVertex3f(x, y, z + 1);
            glVertex3f(x + 1, y, z + 1);
            glVertex3f(x + 1, y, z);
            glVertex3f(x, y, z);
        }
    glEnd();
}

void Restaurant::drawRoof() const {
    glBegin(GL_QUADS);
    for (int i = 0; i < kPlanks; ++i) {
        float a = angleAt(i), b = angleAt(i + 1);
        if (i % 2 == 0) glColor3f(0.58f, 0.38f, 0.21f);
        else            glColor3f(0.48f, 0.30f, 0.15f);
        glNormal3f(0.0f, std::sin(a), std::cos(a));
        glVertex3f(-kRoofSide, archY(a), archZ(a));
        glVertex3f(kRoofSide, archY(a), archZ(a));
        glNormal3f(0.0f, std::sin(b), std::cos(b));
        glVertex3f(kRoofSide, archY(b), archZ(b));
        glVertex3f(-kRoofSide, archY(b), archZ(b));
    }
    glEnd();

    glColor3f(0.64f, 0.45f, 0.26f);
    for (float x : {-kSide, kSide}) {
        glNormal3f(x, 0.0f, 0.0f);
        glBegin(GL_TRIANGLE_FAN);
        glVertex3f(x, kWallTop, kMiddle);
        for (int i = 0; i <= kPlanks; ++i)
            glVertex3f(x, archY(angleAt(i)), archZ(angleAt(i)));
        glEnd();
    }
}
}
