#include "zones/zone2/Zone2.h"
#include "zones/zone2/Texture.h"
#include "core/GL.h"
#include "core/Input.h"

void Zone2::init() {
    const unsigned int wood = zone2::loadTexture(ASSET_DIR "/textures/zone2/wood.bmp");
    restaurant_.init(wood);
    kitchen_.init(wood);
    cashier_.init();
    table_.init();
    burger_.init();
    plaza_.init();
    tablePositions_ = {
        {-7.9f, 0.0f, -7.7f}, {-3.8f, 0.0f, -7.7f},
        {-7.9f, 0.0f, -12.3f}, {-3.8f, 0.0f, -12.3f},
        {3.8f, 0.0f, -7.7f}, {7.9f, 0.0f, -7.7f},
    };
}

void Zone2::update(float dt, const Input& in, bool playerInside) {
    door_.update(dt);
    burger_.update(dt);
    if (playerInside && in.wasPressed(GLFW_KEY_F)) lights_.toggleKitchen();
}

void Zone2::drawOpaque() {
    lights_.begin();
    restaurant_.draw();
    door_.draw();

    glDisable(GL_LIGHT0);
    kitchen_.draw();
    cashier_.draw();
    burger_.draw();
    lights_.draw();
    for (const glm::vec3& position : tablePositions_) table_.draw(position);
    glEnable(GL_LIGHT0);
    lights_.end();

    plaza_.draw(table_);
}

void Zone2::drawTransparent() {
    restaurant_.drawGlass();
}

void Zone2::getColliders(std::vector<AABB>& out) const {
    restaurant_.colliders(out);
    if (door_.blocks()) out.push_back(door_.collider());
    kitchen_.colliders(out);
    out.push_back(cashier_.collider());
    for (const glm::vec3& position : tablePositions_) out.push_back(table_.collider(position));
    plaza_.colliders(table_, out);
}

void Zone2::onInteract(const glm::vec3& localPos) {
    door_.interact(localPos);
}
