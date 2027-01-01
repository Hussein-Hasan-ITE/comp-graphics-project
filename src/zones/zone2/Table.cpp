#include "zones/zone2/Table.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"

namespace zone2 {
void Table::init() {
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);

    glColor3f(0.45f, 0.28f, 0.16f);
    drawCylinder(0.0f, 0.0f, 0.0f, 0.35f, 0.06f);
    drawCylinder(0.0f, 0.0f, 0.0f, 0.08f, 0.8f);
    glColor3f(0.82f, 0.60f, 0.36f);
    drawCylinder(0.0f, 0.8f, 0.0f, 0.7f, 0.06f);
    glColor3f(0.85f, 0.20f, 0.15f);
    drawCylinder(0.2f, 0.86f, 0.1f, 0.05f, 0.2f);

    for (int i = 0; i < 4; ++i) {
        glPushMatrix();
        glRotatef(90.0f * i, 0.0f, 1.0f, 0.0f);
        glColor3f(0.45f, 0.28f, 0.16f);
        drawCylinder(0.95f, 0.0f, 0.0f, 0.2f, 0.45f);
        glColor3f(0.85f, 0.20f, 0.15f);
        drawCylinder(0.95f, 0.45f, 0.0f, 0.23f, 0.07f);
        glPopMatrix();
    }
    glEndList();
}

void Table::draw(const glm::vec3& position) const {
    glPushMatrix();
    glTranslatef(position.x, position.y, position.z);
    glCallList(list_);
    glPopMatrix();
}

AABB Table::collider(const glm::vec3& position) const {
    return AABB::fromCenter(position + glm::vec3(0.0f, 1.0f, 0.0f), {2.4f, 2.0f, 2.4f});
}
}
