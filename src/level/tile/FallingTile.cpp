#include "level/tile/FallingTile.hpp"

FallingTile::FallingTile(int id, int textureId) : Tile::Tile(id, textureId) {
    this->textureId = textureId;
    this->tileId = id;
}

void FallingTile::tryFall(Level* level, int x, int y, int z) {
#ifndef CC_SERVER
    if (level->isRemote) return;
#endif

    int finalY = y;

    while (true) {
        int checkY = finalY-1;
        int tileId = level->getTile(x, checkY, z);
        LiquidType ltype = tileId > 0 ? Tile::tiles[tileId]->getLiquidType() : LiquidType::NOT_LIQUID;
        if (!(tileId == 0 || ltype == LiquidType::WATER || ltype == LiquidType::LAVA) || finalY <= 0) {
            if (finalY != y) {
                tileId = level->getTile(x, finalY, z);
                if (tileId > 0 && Tile::tiles[tileId]->getLiquidType() != LiquidType::NOT_LIQUID) {
                    level->setTileNoUpdate(x, finalY, z, 0);
                }

                level->swap(x, y, z, x, finalY, z);
            }

            return;
        }

        --finalY;
    }
}

void FallingTile::onBlockAdded(Level* level, int x, int y, int z) {
    tryFall(level, x, y, z);
}

void FallingTile::neighborChanged(Level* level, int x, int y, int z, int type) {
    tryFall(level, x, y, z);
}