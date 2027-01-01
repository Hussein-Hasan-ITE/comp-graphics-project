#pragma once
#include "core/Zone.h"
#include "zones/zone2/Burger.h"
#include "zones/zone2/Cashier.h"
#include "zones/zone2/Door.h"
#include "zones/zone2/Kitchen.h"
#include "zones/zone2/Lights.h"
#include "zones/zone2/Plaza.h"
#include "zones/zone2/Restaurant.h"
#include "zones/zone2/Table.h"

class Zone2 : public Zone {
public:
    using Zone::Zone;

    const char* name() const override { return "Krusty Krab"; }
    void init() override;
    void update(float dt, const Input& in, bool playerInside) override;
    void drawOpaque() override;
    void drawTransparent() override;
    void getColliders(std::vector<AABB>& out) const override;
    void onInteract(const glm::vec3& localPos) override;

private:
    zone2::Restaurant restaurant_;
    zone2::Door door_;
    zone2::Kitchen kitchen_;
    zone2::Cashier cashier_;
    zone2::Table table_;
    zone2::Burger burger_;
    zone2::Lights lights_;
    zone2::Plaza plaza_;
    std::vector<glm::vec3> tablePositions_;
};
