#pragma once

namespace zone1 {

class StonePath {
public:
    void init();
    void draw() const;
private:
    void lay(float x0, float z0, float x1, float z1) const;
    unsigned int list_ = 0;
};
}
