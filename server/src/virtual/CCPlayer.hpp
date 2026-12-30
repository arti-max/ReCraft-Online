#pragma once
#include "virtual/CCInventory.hpp"

#include <cstdint>
#include <string>
struct CCPlayer {
    uint8_t hp;
    uint8_t oxygen;
    CCInventory* inv = nullptr;

    float x = 0.f;
    float y = 0.f;
    float z = 0.f;
    float rot = 0.f;

    std::string getSaveData();
};