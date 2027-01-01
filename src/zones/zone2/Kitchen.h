#pragma once
#include "core/Collision.h"
#include <vector>

namespace zone2 {
class Kitchen {
public:
    void init(unsigned int wood);
    void draw() const;
    void colliders(std::vector<AABB>& out) const;

private:
    void drawDivider(unsigned int wood) const;
    void drawFridge() const;
    void drawCounter() const;
    void drawShelf() const;
    void drawGrill() const;

    std::vector<AABB> divider_;
    std::vector<AABB> solid_;
    unsigned int list_ = 0;
};
}
