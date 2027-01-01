#include "zones/zone2/Zone2.h"

void Zone2::init() {
    restaurant_.init();
    kitchen_.init();
    cashier_.init();
    table_.init();
    tablePositions_ = {
        {-7.9f, 0.0f, -7.7f}, {-3.8f, 0.0f, -7.7f},
        {-7.9f, 0.0f, -12.3f}, {-3.8f, 0.0f, -12.3f},
        {3.8f, 0.0f, -7.7f}, {7.9f, 0.0f, -7.7f},
    };
}

void Zone2::update(float dt, const Input&, bool) {
    door_.update(dt);
}

void Zone2::drawOpaque() {
    restaurant_.draw();
    door_.draw();
    kitchen_.draw();
    cashier_.draw();
    for (const glm::vec3& position : tablePositions_) table_.draw(position);
}

void Zone2::getColliders(std::vector<AABB>& out) const {
    restaurant_.colliders(out);
    if (door_.blocks()) out.push_back(door_.collider());
    kitchen_.colliders(out);
    out.push_back(cashier_.collider());
    for (const glm::vec3& position : tablePositions_) out.push_back(table_.collider(position));
}

void Zone2::onInteract(const glm::vec3& localPos) {
    door_.interact(localPos);
}
