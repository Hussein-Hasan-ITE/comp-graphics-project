#pragma once
#include "core/Collision.h"
#include <glm/glm.hpp>

namespace zone2 {
class Door {
public:
    void update(float dt);
    void draw() const;
    void interact(const glm::vec3& player);

    bool blocks() const;
    AABB collider() const;

private:
    void drawLeaf(float side) const;

    bool open_ = false;
    float angle_ = 0.0f;
};
}
