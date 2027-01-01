#pragma once
#include "core/Collision.h"

namespace zone1 {

class Door {
public:
    void update(float dt);
    void draw() const;
    void toggle() { open_ = !open_; }
    bool closed() const { return !open_ && angle_ < 1.0f; }
private:
    bool open_ = false;
    float angle_ = 0.0f;
};
}
