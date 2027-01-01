#include "zones/zone2/Draw.h"
#include "core/GL.h"
#include "core/Shapes.h"
#include <cmath>

namespace zone2 {
namespace {
constexpr float kCell = 0.5f;
constexpr float kTextureSize = 2.0f;

void vertex(const glm::vec3& p, float s, float t) {
    glTexCoord2f(s, t);
    glVertex3f(p.x, p.y, p.z);
}

void drawFace(const glm::vec3& corner, const glm::vec3& right, const glm::vec3& up) {
    const float width = glm::length(right), height = glm::length(up);
    const int columns = static_cast<int>(std::ceil(width / kCell));
    const int rows = static_cast<int>(std::ceil(height / kCell));
    const glm::vec3 dx = right / static_cast<float>(columns);
    const glm::vec3 dy = up / static_cast<float>(rows);
    const float ds = width / columns / kTextureSize;
    const float dt = height / rows / kTextureSize;
    const glm::vec3 normal = glm::normalize(glm::cross(right, up));

    glNormal3f(normal.x, normal.y, normal.z);
    glBegin(GL_QUADS);
    for (int i = 0; i < columns; ++i)
        for (int j = 0; j < rows; ++j) {
            glm::vec3 p = corner + dx * static_cast<float>(i) + dy * static_cast<float>(j);
            float s = ds * i, t = dt * j;
            vertex(p, s, t);
            vertex(p + dx, s + ds, t);
            vertex(p + dx + dy, s + ds, t + dt);
            vertex(p + dy, s, t + dt);
        }
    glEnd();
}
}

void drawBox(const AABB& b) {
    glm::vec3 center = (b.min + b.max) * 0.5f;
    glm::vec3 size = b.max - b.min;
    glPushMatrix();
    glTranslatef(center.x, center.y, center.z);
    Shapes::box(size.x, size.y, size.z);
    glPopMatrix();
}

void drawCylinder(float x, float y, float z, float radius, float height) {
    glPushMatrix();
    glTranslatef(x, y, z);
    Shapes::cylinder(radius, height);
    glPopMatrix();
}

void drawSphere(float x, float y, float z, float radius) {
    glPushMatrix();
    glTranslatef(x, y, z);
    Shapes::sphere(radius, 16, 12);
    glPopMatrix();
}

void drawWall(const AABB& b) {
    const glm::vec3 size = b.max - b.min;
    const glm::vec3 x(size.x, 0.0f, 0.0f), y(0.0f, size.y, 0.0f), z(0.0f, 0.0f, size.z);
    drawFace(b.min + z, x, y);
    drawFace(b.min + x, -x, y);
    drawFace(b.min, z, y);
    drawFace(b.min + x + z, -z, y);
    drawFace(b.min + y + z, x, -z);
    drawFace(b.min, x, z);
}
}
