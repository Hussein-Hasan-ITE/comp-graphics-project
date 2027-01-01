#pragma once

#include <glm/glm.hpp>

class Input;

class CameraTarget {
public:
    virtual ~CameraTarget() = default;
    virtual glm::vec3 seatPosition() const = 0;    // WORLD coordinates
    virtual float headingDegrees() const = 0;      // 0 = looking along -Z, positive = turn left
    virtual void drive(float dt, const Input& in) = 0;
};
