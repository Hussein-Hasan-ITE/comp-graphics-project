#pragma once
#include "core/Collision.h"
#include <vector>

namespace zone2 {
class Restaurant {
public:
    void init(unsigned int wood);
    void draw() const;
    void drawGlass() const;
    void colliders(std::vector<AABB>& out) const;

private:
    void buildWalls();
    void buildColliders();
    void drawFloor() const;
    void drawRoof() const;

    std::vector<AABB> walls_;
    std::vector<AABB> windows_;
    std::vector<AABB> solid_;
    unsigned int list_ = 0;
};
}
