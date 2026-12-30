#pragma once
#include "level/render/LevelListener.hpp"
#include "Server.hpp"

class ServerLevelListener : public LevelListener {
    Server* server;
public:
    ServerLevelListener(Server* s) : server(s) {}

    void tileChanged(int x, int y, int z) override {
        server->sendBlockUpdate(x, y, z, server->level->getTile(x, y, z));
    }
    void lightColumnChanged(int, int, int, int) override {}
    void allChanged() override {}
};