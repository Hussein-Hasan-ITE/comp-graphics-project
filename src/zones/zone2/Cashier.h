#pragma once
#include "core/Collision.h"

namespace zone2 {
class Cashier {
public:
    void init();
    void draw() const;
    AABB collider() const;

private:
    void drawCounter() const;
    void drawRegister() const;

    unsigned int list_ = 0;
};
}
