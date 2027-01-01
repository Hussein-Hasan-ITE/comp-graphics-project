#pragma once

namespace zone1 {

class Lamp {
public:
    explicit Lamp(float bulbY = 5.8f) : y_(bulbY) {}
    void begin() const;
    void end() const;
    void draw() const;
    void toggle() { on_ = !on_; }
private:
    bool on_ = true;
    float y_;
};
}
