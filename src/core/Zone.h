#pragma once

#include "core/Collision.h"
#include <glm/glm.hpp>
#include <vector>

class Input;
class CameraTarget;

class Zone {
public:
    explicit Zone(const glm::vec3& origin) : origin_(origin) {}
    virtual ~Zone() = default;

    virtual const char* name() const = 0;

    virtual void init() {}                                   // once, after OpenGL is ready
    virtual void update(float dt, const Input& in, bool playerInside) {}  // animation, every frame
    virtual void drawOpaque() = 0;                           // every frame
    virtual void drawTransparent() {}                        // every frame, after all opaque

    // Walls and solid objects, LOCAL coordinates. Called every frame,
    // so a door can add its box only while it is closed.
    virtual void getColliders(std::vector<AABB>& out) const {}

    // Player pressed E while inside this zone. localPos is in LOCAL coordinates.
    virtual void onInteract(const glm::vec3& localPos) {}

    // Return a boat/submarine the player can drive with camera mode 3.
    virtual CameraTarget* seat() { return nullptr; }

    const glm::vec3& origin() const { return origin_; }
    bool contains(const glm::vec3& worldPos) const {
        glm::vec3 p = worldPos - origin_;
        return p.x >= -kHalfSize && p.x <= kHalfSize && p.z >= -kHalfSize && p.z <= kHalfSize;
    }

    static constexpr float kHalfSize = 25.0f;   // each zone is 50 x 50 meters

protected:
    glm::vec3 origin_;
};
