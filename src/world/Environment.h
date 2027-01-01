#pragma once

class Input;

class Environment {
public:
    void init();
    void update(float dt);
    void apply() const;            // called at the start of every frame (clear color, fog)
    void drawTransparent() const;  // particles, light rays: drawn after the zones' glass
};
