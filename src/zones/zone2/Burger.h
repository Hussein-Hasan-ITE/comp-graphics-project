#pragma once

namespace zone2 {
class Burger {
public:
    void init();
    void update(float dt);
    void draw() const;

private:
    unsigned int list_ = 0;
    float time_ = 0.0f;
};
}
