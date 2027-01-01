#include "zones/zone2/Cashier.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"
#include "core/Shapes.h"

namespace zone2 {
namespace {
const glm::vec3 kPosition(5.5f, 0.0f, -11.6f);
}

void Cashier::init() {
    list_ = glGenLists(1);
    glNewList(list_, GL_COMPILE);
    glPushMatrix();
    glTranslatef(kPosition.x, kPosition.y, kPosition.z);
    drawCounter();
    drawRegister();
    glPopMatrix();
    glEndList();
}

void Cashier::draw() const { glCallList(list_); }

AABB Cashier::collider() const {
    return AABB::fromCenter(kPosition + glm::vec3(0.0f, 1.0f, 0.0f), {4.4f, 2.0f, 1.5f});
}

void Cashier::drawCounter() const {
    glPushMatrix();
    glScalef(3.0f, 1.0f, 1.0f);
    for (int i = 0; i < 3; ++i) {
        if (i % 2 == 0) glColor3f(0.62f, 0.38f, 0.20f);
        else            glColor3f(0.78f, 0.52f, 0.28f);
        drawCylinder(0.0f, 0.35f * i, 0.0f, 0.5f + 0.08f * i, 0.35f);
    }
    glColor3f(0.90f, 0.78f, 0.55f);
    drawCylinder(0.0f, 1.05f, 0.0f, 0.74f, 0.08f);
    glPopMatrix();
}

void Cashier::drawRegister() const {
    glColor3f(0.35f, 0.38f, 0.42f);
    drawBox({{-0.4f, 1.13f, -0.3f}, {0.4f, 1.4f, 0.3f}});
    glColor3f(0.75f, 0.77f, 0.80f);
    drawBox({{-0.35f, 1.16f, -0.36f}, {0.35f, 1.26f, -0.3f}});

    glColor3f(0.35f, 0.85f, 0.75f);
    glPushMatrix();
    glTranslatef(0.0f, 1.58f, 0.05f);
    glRotatef(20.0f, 1.0f, 0.0f, 0.0f);
    Shapes::box(0.6f, 0.34f, 0.05f);
    glPopMatrix();

    glColor3f(0.85f, 0.70f, 0.25f);
    glPushMatrix();
    glTranslatef(1.2f, 1.13f, 0.2f);
    Shapes::sphere(0.1f, 12, 8);
    glPopMatrix();
}
}
