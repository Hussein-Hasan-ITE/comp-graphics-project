#include "zones/zone2/Door.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <algorithm>

namespace zone2 {
namespace {
constexpr float kDoorZ = -6.0f;
constexpr float kLeaf = 1.2f;
constexpr float kHeight = 2.6f;
constexpr float kSpeed = 120.0f;
}

void Door::update(float dt) {
    if (open_) angle_ = std::min(angle_ + kSpeed * dt, 90.0f);
    else       angle_ = std::max(angle_ - kSpeed * dt, 0.0f);
}

void Door::draw() const {
    drawLeaf(-1.0f);
    drawLeaf(1.0f);
}

void Door::drawLeaf(float side) const {
    glPushMatrix();
    glTranslatef(side * kLeaf, 0.0f, kDoorZ);
    glRotatef(side * angle_, 0.0f, 1.0f, 0.0f);

    glColor3f(0.16f, 0.45f, 0.55f);
    drawBox(AABB::fromCenter({-side * kLeaf / 2, kHeight / 2, 0.0f}, {kLeaf, kHeight, 0.1f}));

    glColor3f(0.85f, 0.70f, 0.25f);
    glTranslatef(-side * 1.0f, 1.2f, 0.1f);
    Shapes::sphere(0.08f, 12, 8);
    glPopMatrix();
}

void Door::interact(const glm::vec3& player) {
    float distance = glm::length(glm::vec2(player.x, player.z - kDoorZ));
    if (distance > 4.0f) return;
    if (open_ && distance < 1.5f) return;
    open_ = !open_;
}

bool Door::blocks() const { return angle_ < 45.0f; }

AABB Door::collider() const {
    return AABB::fromCenter({0.0f, kHeight / 2, kDoorZ}, {2 * kLeaf, kHeight, 0.3f});
}
}
