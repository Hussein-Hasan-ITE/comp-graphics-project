#pragma once
#include "core/Collision.h"
#include "core/GL.h"
#include "core/Shapes.h"

namespace zone2 {
inline void drawBox(const AABB& b) {
    glm::vec3 center = (b.min + b.max) * 0.5f;
    glm::vec3 size = b.max - b.min;
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    Shapes::box(size.x, size.y, size.z);
    glPopMatrix();
}

inline void drawCylinder(float x, float y, float z, float radius, float height) {
    glPushMatrix();
    glTranslatef(x, y, z);
    Shapes::cylinder(radius, height);
    glPopMatrix();
}
}
