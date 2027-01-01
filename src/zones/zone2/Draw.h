#pragma once
#include "core/Collision.h"

namespace zone2 {
void drawBox(const AABB& b);
void drawCylinder(float x, float y, float z, float radius, float height);
void drawSphere(float x, float y, float z, float radius);
void drawWall(const AABB& b);
}
