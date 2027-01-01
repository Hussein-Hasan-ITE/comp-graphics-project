#pragma once

namespace Shapes {
    void box(float width, float height, float depth);
    void cylinder(float radius, float height, int slices = 24);   // along +Y, base at y=0
    void sphere(float radius, int slices = 24, int stacks = 16);
    void quadXZ(float width, float depth, float texRepeat = 1.0f); // flat, facing +Y
}
