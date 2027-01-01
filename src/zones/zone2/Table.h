#pragma once
#include "core/Collision.h"
#include <glm/glm.hpp>

namespace zone2 {
class Table {
public:
    void init();
    void draw(const glm::vec3& position) const;
    AABB collider(const glm::vec3& position) const;

private:
    unsigned int list_ = 0;
};
}
