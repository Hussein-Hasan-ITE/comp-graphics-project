#pragma once
#include "core/Collision.h"
#include "zones/zone2/Table.h"
#include <vector>

namespace zone2 {
class Plaza {
public:
    void init();
    void draw(const Table& table) const;
    void colliders(const Table& table, std::vector<AABB>& out) const;

private:
    void drawGround() const;
    void drawSign(unsigned int picture) const;
    void drawUmbrella() const;

    std::vector<glm::vec3> tablePositions_;
    unsigned int groundList_ = 0;
    unsigned int umbrellaList_ = 0;
};
}
