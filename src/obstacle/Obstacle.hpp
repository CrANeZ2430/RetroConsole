#pragma once

#include <LedControl.h>
#include "physics/Physics.hpp"

struct Obstacle{
    Coordinate pieces[4];
    uint8_t obstType;
    uint8_t rotation;
    uint8_t count;
};

bool moveObstacle(LedControl lcs[2], uint32_t board[16], const Direction* dir, Obstacle* obst, bool spawning);
void initObstacle(Obstacle* obst);
bool rotateObstacle(LedControl lcs[2], uint32_t board[16], Obstacle* obst, bool spawning);