#pragma once
#include "Entity.hpp"

#ifndef CC_SERVER
#include "render/Textures.hpp"
#include "render/Tessellator.hpp"
#include "item/TNTModel.hpp"
#endif

class TNT : public Entity {
private:
    int ticks = 0;

    float xd = 0.0f;
    float yd = 0.0f;
    float zd = 0.0f;
#ifndef CC_SERVER
    TNTModel* model = nullptr;
#endif
public:
    TNT(Level* level,  float x, float y, float z);
    void tick() override;
    void hurt(Entity* e, int dmg) override;
    bool isPickable() override;
#ifndef CC_SERVER
    void render(float partialTicks, Textures* textures) override;
#endif
};