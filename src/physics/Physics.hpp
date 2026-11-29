#pragma once

#include <stdint.h>

static constexpr uint8_t MAX_X = 15;
static constexpr uint8_t MAX_Y = 31;

struct Direction{
    int8_t dx;
    int8_t dy;
};

struct Coordinate{
    uint8_t x;
    uint8_t y;
};

bool compareCoordinates(const Coordinate* coord1, const Coordinate* coord2);