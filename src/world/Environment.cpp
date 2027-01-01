#include "world/Environment.h"
#include "core/GL.h"
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
const float kSurface = 40.0f;
const float kHalfSize = 120.0f;

float randomBetween(float low, float high) {
    return low + (high - low) * rand() / RAND_MAX;
}

glm::vec3 openWaterPoint() {
    const float along = randomBetween(-70.0f, 70.0f);
    const float side = randomBetween(-9.0f, 9.0f);
    if (rand() % 2 == 0) return {side, 0.0f, along};
    return {along, 0.0f, side};
}

void rayPart(const glm::vec3& dark, const glm::vec3& bright, const glm::vec3& side, float glow) {
    glColor4f(0.6f, 0.9f, 1.0f, 0.0f);
    glVertex3f(dark.x + side.x, dark.y, dark.z + side.z);
    glVertex3f(dark.x, dark.y, dark.z);
    glColor4f(0.6f, 0.9f, 1.0f, glow);
    glVertex3f(bright.x, bright.y, bright.z);
    glColor4f(0.6f, 0.9f, 1.0f, 0.0f);
    glVertex3f(bright.x + side.x, bright.y, bright.z + side.z);
}
}

void Environment::init() {
    for (int i = 0; i < 220; ++i) {
        glm::vec3 position = openWaterPoint();
        position.y = randomBetween(0.0f, kSurface);
        bubbles_.push_back({position, randomBetween(0.06f, 0.28f)});
    }
    for (int i = 0; i < 26; ++i) rays_.push_back(openWaterPoint());

    sphereList_ = glGenLists(1);
    glNewList(sphereList_, GL_COMPILE);
    GLUquadric* quadric = gluNewQuadric();
    gluSphere(quadric, 1.0, 14, 10);
    gluDeleteQuadric(quadric);
    glEndList();
}

void Environment::update(float dt) {
    time_ += dt;
    for (Bubble& bubble : bubbles_) {
        bubble.position.y += (1.0f + 8.0f * bubble.radius) * dt;
        if (bubble.position.y > kSurface) bubble.position.y = -0.3f;
    }
}

void Environment::apply() const {
    const GLfloat water[] = {0.05f, 0.25f, 0.40f, 1.0f};
    glClearColor(water[0], water[1], water[2], water[3]);

    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_EXP2);
    glFogfv(GL_FOG_COLOR, water);
    glFogf(GL_FOG_DENSITY, 0.008f);
}

void Environment::drawTransparent() const {
    const GLfloat black[] = {0.0f, 0.0f, 0.0f, 1.0f};
    glPushAttrib(GL_ALL_ATTRIB_BITS);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE);
    glFogfv(GL_FOG_COLOR, black);

    drawBubbles();
    glDisable(GL_LIGHTING);
    drawSurface();
    drawRays();
    glPopAttrib();
}

void Environment::drawBubbles() const {
    const GLfloat white[] = {1.0f, 1.0f, 1.0f, 1.0f};
    glMaterialfv(GL_FRONT, GL_SPECULAR, white);
    glMaterialf(GL_FRONT, GL_SHININESS, 40.0f);
    glColor4f(0.75f, 0.92f, 1.0f, 0.20f);

    for (const Bubble& bubble : bubbles_) {
        const glm::vec3& p = bubble.position;
        glPushMatrix();
        glTranslatef(p.x + 0.3f * std::sin(p.y), p.y, p.z);
        glScalef(bubble.radius, bubble.radius, bubble.radius);
        glCallList(sphereList_);
        glPopMatrix();
    }
}

void Environment::surfacePoint(float x, float z) const {
    const float wave = std::sin(0.21f * x + 0.6f * time_) + std::sin(0.17f * z + 0.5f * time_)
                     + std::sin(0.13f * (x + z) - 0.7f * time_);
    const float ridge = 1.0f - std::fabs(wave) / 3.0f;
    const float fade = std::max(0.0f, 1.0f - (x * x + z * z) / (kHalfSize * kHalfSize));
    glColor4f(0.45f, 0.80f, 0.95f, fade * (0.10f + 0.5f * ridge * ridge * ridge * ridge));
    glVertex3f(x, kSurface + 0.4f * wave, z);
}

void Environment::drawSurface() const {
    const float cell = 2.0f;
    glEnable(GL_CULL_FACE);
    for (float z = -kHalfSize; z < kHalfSize; z += cell) {
        glBegin(GL_QUAD_STRIP);
        for (float x = -kHalfSize; x <= kHalfSize; x += cell) {
            surfacePoint(x, z + cell);
            surfacePoint(x, z);
        }
        glEnd();
    }
    glDisable(GL_CULL_FACE);
}

void Environment::drawRays() const {
    const glm::vec3 toSurface = kSurface * glm::vec3(0.3f, 1.0f, 0.2f);
    const glm::vec3 sides[] = {{2, 0, 0}, {-2, 0, 0}, {0, 0, 2}, {0, 0, -2}};

    glBegin(GL_QUADS);
    for (size_t i = 0; i < rays_.size(); ++i) {
        const glm::vec3 bottom = rays_[i], top = bottom + toSurface;
        const glm::vec3 bright = bottom + 0.75f * toSurface;
        const float glow = 0.16f + 0.08f * std::sin(0.6f * time_ + i);
        for (const glm::vec3& side : sides) {
            rayPart(bottom, bright, side, glow);
            rayPart(top, bright, side, glow);
        }
    }
    glEnd();
}
