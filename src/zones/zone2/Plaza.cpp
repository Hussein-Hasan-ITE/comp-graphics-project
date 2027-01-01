#include "zones/zone2/Plaza.h"
#include "zones/zone2/Draw.h"
#include "zones/zone2/Texture.h"
#include "core/GL.h"
#include <cmath>

namespace zone2 {
void Plaza::init() {
    tablePositions_ = {{-11.0f, 0.0f, 3.0f}, {-11.0f, 0.0f, 11.0f}, {11.0f, 0.0f, 3.0f}};
    const unsigned int picture = loadTexture(ASSET_DIR "/textures/zone2/sign.bmp");

    groundList_ = glGenLists(1);
    glNewList(groundList_, GL_COMPILE);
    drawGround();
    drawSign(picture);
    glEndList();

    umbrellaList_ = glGenLists(1);
    glNewList(umbrellaList_, GL_COMPILE);
    drawUmbrella();
    glEndList();
}

void Plaza::draw(const Table& table) const {
    glCallList(groundList_);
    for (const glm::vec3& position : tablePositions_) {
        table.draw(position);
        glPushMatrix();
        glTranslatef(position.x, position.y, position.z);
        glCallList(umbrellaList_);
        glPopMatrix();
    }
}

void Plaza::colliders(const Table& table, std::vector<AABB>& out) const {
    for (const glm::vec3& position : tablePositions_) {
        out.push_back(table.collider(position));
        out.push_back(AABB::fromCenter(position + glm::vec3(0.0f, 2.4f, 0.0f), {3.2f, 0.6f, 3.2f}));
    }
    out.push_back({{9.5f, 0.0f, 9.9f}, {14.5f, 4.7f, 10.1f}});
}

void Plaza::drawGround() const {
    const float y = 0.02f, size = 2.0f;
    glNormal3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    for (int i = 0; i < 18; ++i)
        for (int j = 0; j < 15; ++j) {
            const bool path = i == 8 || i == 9;
            if (!path && j >= 12) continue;

            if (path)                  glColor3f(0.80f, 0.50f, 0.38f);
            else if ((i + j) % 2 == 0) glColor3f(0.74f, 0.62f, 0.48f);
            else                       glColor3f(0.60f, 0.49f, 0.37f);

            float x = -18.0f + size * i, z = -6.0f + size * j;
            glVertex3f(x, y, z + size);
            glVertex3f(x + size, y, z + size);
            glVertex3f(x + size, y, z);
            glVertex3f(x, y, z);
        }
    glEnd();
}

void Plaza::drawSign(unsigned int picture) const {
    glColor3f(0.45f, 0.28f, 0.16f);
    drawCylinder(9.7f, 0.0f, 10.0f, 0.15f, 5.0f);
    drawCylinder(14.3f, 0.0f, 10.0f, 0.15f, 5.0f);

    glDisable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, picture);
    glColor3f(1.0f, 1.0f, 1.0f);
    drawBox({{9.5f, 2.2f, 9.8f}, {14.5f, 4.7f, 10.2f}});
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
}

void Plaza::drawUmbrella() const {
    const float radius = 1.6f, bottom = 2.1f, top = 2.7f;
    glColor3f(0.85f, 0.85f, 0.82f);
    drawCylinder(0.0f, 0.86f, 0.0f, 0.05f, top - 0.86f);

    glBegin(GL_TRIANGLES);
    for (int i = 0; i < 8; ++i) {
        float a = glm::radians(45.0f * i), b = glm::radians(45.0f * (i + 1));
        float middle = (a + b) / 2;
        if (i % 2 == 0) glColor3f(0.85f, 0.20f, 0.15f);
        else            glColor3f(0.95f, 0.92f, 0.85f);
        glNormal3f((top - bottom) * std::cos(middle), radius, (top - bottom) * std::sin(middle));
        glVertex3f(0.0f, top, 0.0f);
        glVertex3f(radius * std::cos(b), bottom, radius * std::sin(b));
        glVertex3f(radius * std::cos(a), bottom, radius * std::sin(a));
    }
    glEnd();
}
}
