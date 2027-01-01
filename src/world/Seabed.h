#pragma once

class Seabed {
public:
    void init();
    void draw() const;
    float heightAt(float x, float z) const;   // floor height at a world position

private:
    unsigned int displayList_ = 0;
};
