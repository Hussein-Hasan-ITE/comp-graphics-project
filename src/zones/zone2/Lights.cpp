#include "zones/zone2/Lights.h"
#include "zones/zone2/Draw.h"
#include "core/GL.h"

namespace zone2 {
namespace {
const glm::vec3 kHall(0.0f, 4.6f, -10.0f);
const glm::vec3 kGrill(4.5f, 2.2f, -19.2f);
}

void Lights::begin() const {
    const float hallPosition[] = {kHall.x, kHall.y, kHall.z, 1.0f};
    const float hallColor[] = {1.0f, 0.80f, 0.55f, 1.0f};
    glLightfv(GL_LIGHT3, GL_POSITION, hallPosition);
    glLightfv(GL_LIGHT3, GL_DIFFUSE, hallColor);
    glLightf(GL_LIGHT3, GL_LINEAR_ATTENUATION, 0.06f);
    glEnable(GL_LIGHT3);

    if (!kitchenOn_) return;
    const float grillPosition[] = {kGrill.x, kGrill.y, kGrill.z, 1.0f};
    const float grillColor[] = {1.0f, 0.95f, 0.80f, 1.0f};
    const float down[] = {0.0f, -1.0f, 0.0f};
    glLightfv(GL_LIGHT4, GL_POSITION, grillPosition);
    glLightfv(GL_LIGHT4, GL_DIFFUSE, grillColor);
    glLightfv(GL_LIGHT4, GL_SPOT_DIRECTION, down);
    glLightf(GL_LIGHT4, GL_SPOT_CUTOFF, 60.0f);
    glLightf(GL_LIGHT4, GL_SPOT_EXPONENT, 3.0f);
    glEnable(GL_LIGHT4);
}

void Lights::end() const {
    glDisable(GL_LIGHT3);
    glDisable(GL_LIGHT4);
}

void Lights::draw() const {
    glColor3f(0.25f, 0.25f, 0.28f);
    drawCylinder(kHall.x, kHall.y + 0.2f, kHall.z, 0.03f, 5.2f);
    drawCylinder(kHall.x, kHall.y + 0.1f, kHall.z, 0.45f, 0.12f);

    glDisable(GL_LIGHTING);
    glColor3f(1.0f, 0.92f, 0.65f);
    drawSphere(kHall.x, kHall.y, kHall.z, 0.22f);
    if (kitchenOn_) glColor3f(1.0f, 0.97f, 0.85f);
    else            glColor3f(0.25f, 0.25f, 0.28f);
    drawSphere(kGrill.x, kGrill.y, kGrill.z, 0.12f);
    glEnable(GL_LIGHTING);
}

void Lights::toggleKitchen() { kitchenOn_ = !kitchenOn_; }
}
