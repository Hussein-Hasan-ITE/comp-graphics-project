#pragma once
#include <glm/glm.hpp>
#include <vector>

class Environment {
public:
    void init();
    void update(float dt);
    void apply() const;
    void drawTransparent() const;

private:
    struct Bubble {
        glm::vec3 position;
        float radius;
    };

    void drawBubbles() const;
    void drawSurface() const;
    void drawRays() const;
    void surfacePoint(float x, float z) const;

    std::vector<Bubble> bubbles_;
    std::vector<glm::vec3> rays_;
    unsigned int sphereList_ = 0;
    float time_ = 0.0f;
};
