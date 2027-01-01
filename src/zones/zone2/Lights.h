#pragma once

namespace zone2 {
class Lights {
public:
    void begin() const;
    void end() const;
    void draw() const;
    void toggleKitchen();

private:
    bool kitchenOn_ = true;
};
}
