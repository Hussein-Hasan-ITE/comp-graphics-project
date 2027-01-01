#include "zones/zone2/Burger.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <algorithm>
#include <cmath>

namespace zone2 {
namespace {
const glm::vec3 kPlace(4.5f, 0.96f, -19.2f);
constexpr float kPeriod = 2.5f;
constexpr float kJumpTime = 1.0f;
constexpr float kJumpHeight = 0.75f;
constexpr float kMiddle = 0.14f;
}

void Burger::init() {
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    glColor3f(0.90f, 0.62f, 0.30f);
    drawCylinder(0.0f, 0.0f, 0.0f, 0.24f, 0.07f);
    glColor3f(0.42f, 0.20f, 0.10f);
    drawCylinder(0.0f, 0.07f, 0.0f, 0.25f, 0.06f);
    glColor3f(0.35f, 0.72f, 0.25f);
    drawCylinder(0.0f, 0.13f, 0.0f, 0.28f, 0.03f);

    glColor3f(0.90f, 0.62f, 0.30f);
    glPushMatrix();
    glTranslatef(0.0f, 0.16f, 0.0f);
    glScalef(1.0f, 0.5f, 1.0f);
    Shapes::sphere(0.24f, 20, 14);
    glPopMatrix();
    glEndList();
}

void Burger::update(float dt) {
    time_ = std::fmod(time_ + dt, kPeriod);
}

void Burger::draw() const {
    const float p = std::min(time_ / kJumpTime, 1.0f);
    const float height = 4.0f * kJumpHeight * p * (1.0f - p);
    glPushMatrix();
    glTranslatef(kPlace.x, kPlace.y + kMiddle + height, kPlace.z);
    glRotatef(360.0f * p, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -kMiddle, 0.0f);
    glCallList(list_);
    glPopMatrix();
}
}
