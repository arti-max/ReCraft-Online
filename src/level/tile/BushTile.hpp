#pragma once
#include "level/tile/Tile.hpp"
#include <cmath>

class Bush : public Tile {
public:
    Bush(int id, int textureId);
    void tick(Level* level, int x, int y, int z, Random* random) override;
    AABB* getAABB(int x, int y, int z) const override;
    bool blocksLight() override;
    bool isSolid() override;

#ifndef CC_SERVER
    bool render(Tessellator& t, Level* level, int x, int y, int z) override;
    bool render(Tessellator& t, float x, float y, float z);
    void renderPreview(Tessellator& t) override;
#endif
};