#include "Obstacle.hpp"
#include "../display/Display.hpp"
#include "../joystick/Joystick.hpp"

void drawObstacle(uint32_t board[16], const Obstacle* obst){
    for (size_t i = 0; i < obst->count; ++i) {
        setPixel(board, &obst->pieces[i], true);
    }
}

static bool isOwnPiece(const Obstacle *obst, const Coordinate* target) {
    for (uint8_t j = 0; j < obst->count; ++j) {
        if (compareCoordinates(target, &obst->pieces[j])) {
            return true;
        }
    }
    return false;
}

static bool canMoveObstacleX(uint32_t board[16], const Obstacle* obst, const Direction* dir, bool isSpawning){
    for (uint8_t i = 0; i < obst->count; ++i) {
        const int nextX = obst->pieces[i].x + dir->dx;
        const int nextY = obst->pieces[i].y + dir->dy;

        if (((nextY < 0 || nextY > MAX_Y) && !isSpawning) || (nextX < 0 || nextX > MAX_X)) {
        return false;
        }

        Coordinate nextCoord{static_cast<uint8_t>(nextX), static_cast<uint8_t>(nextY)};
        if (!isOwnPiece(obst, &nextCoord) && getPixel(board, &nextCoord)) {
        return false;
        }
    }
    
    return true;
}

static bool canMoveObstacleY(uint32_t board[16], const Obstacle* obst, const Direction* dir, bool spawning){
    for (uint8_t i = 0; i < obst->count; ++i) {
        int nextY = obst->pieces[i].y + dir->dy;

        if (nextY < 0 || (nextY > MAX_Y && !spawning)) {
            return false;
        }

        Coordinate nextCoord{obst->pieces[i].x, static_cast<uint8_t>(nextY)};
        if (!isOwnPiece(obst, &nextCoord) && getPixel(board, &nextCoord)) {
            return false;
        }
    }
    
    return true;
}

bool moveObstacle(LedControl lcs[2], uint32_t board[16], const Direction* dir, Obstacle* obst, bool spawning){
    uint8_t dx = dir->dx;
    uint8_t dy = dir->dy;
        
    if (!canMoveObstacleY(board, obst, dir, spawning)){
        return false;
    }

    if (!canMoveObstacleX(board, obst, dir, spawning)){
        dx = 0;
    }

    for (uint8_t i = 0; i < obst->count; ++i){
        setPixel(board, &obst->pieces[i], false);
    }

    for (uint8_t i = 0; i < obst->count; ++i){
        if (dx != 0) {
            obst->pieces[i].x += dx;
        }
        if (dy != 0) {
            obst->pieces[i].y += dy;
        }

        setPixel(board, &obst->pieces[i], true);
    }

    flushBuffer(lcs, board);
    return true;
}

void initObstacle(Obstacle* obst) {
    if (!obst || !obst->pieces) {
        return;
    }

    const auto obstacleNumber = static_cast<uint8_t>(random(0, 6));

    switch (obstacleNumber) {
        case 0: {
            const auto randomX = static_cast<uint8_t>(random(0, 15));
            obst->pieces[0] = { randomX, 34 };
            obst->pieces[1] = { randomX, 33 };
            obst->pieces[2] = { randomX, 32 };
            obst->pieces[3] = { static_cast<uint8_t>(randomX + 1), 32 };
            obst->count = 4;
            obst->obstType = 0;
            obst->rotation = 0;
            break;
        }
        case 1: {
            const auto randomX = static_cast<uint8_t>(random(0, 15));
            obst->pieces[0] = { static_cast<uint8_t>(randomX + 1), 34 };
            obst->pieces[1] = { static_cast<uint8_t>(randomX + 1), 33 };
            obst->pieces[2] = { static_cast<uint8_t>(randomX + 1), 32 };
            obst->pieces[3] = { randomX, 32 };
            obst->count = 4;
            obst->obstType = 1;
            obst->rotation = 0;
            break;
        }
        case 2: {
            const auto randomX = static_cast<uint8_t>(random(0, 15));
            obst->pieces[0] = { randomX, 32 };
            obst->pieces[1] = { randomX, 33 };
            obst->pieces[2] = { static_cast<uint8_t>(randomX + 1), 32 };
            obst->pieces[3] = { static_cast<uint8_t>(randomX + 1), 33 };
            obst->count = 4;
            obst->obstType = 2;
            obst->rotation = 0;
            break;
        }
        case 3: {
            const auto randomX = static_cast<uint8_t>(random(1, 14));
            obst->pieces[0] = { static_cast<uint8_t>(randomX - 1), 33 };
            obst->pieces[1] = { randomX, 33 };
            obst->pieces[2] = { randomX, 32 };
            obst->pieces[4] = { static_cast<uint8_t>(randomX + 1), 33 };
            obst->count = 5;
            obst->obstType = 3;
            obst->rotation = 0;
            break;
        }
        case 4: {
            const auto randomX = static_cast<uint8_t>(random(1, 14));
            obst->pieces[0] = {static_cast<uint8_t>(randomX - 1), 32};
            obst->pieces[1] = {randomX, 32};
            obst->pieces[2] = {randomX, 33};
            obst->pieces[3] = {static_cast<uint8_t>(randomX + 1), 33};
            obst->count = 4;
            obst->obstType = 4;
            obst->rotation = 0;
            break;
        }
        case 5: {
            const auto randomX = static_cast<uint8_t>(random(1, 14));
            obst->pieces[0] = {static_cast<uint8_t>(randomX - 1), 33};
            obst->pieces[1] = {randomX, 33};
            obst->pieces[2] = {randomX, 32};
            obst->pieces[3] = {static_cast<uint8_t>(randomX + 1), 32};
            obst->count = 4;
            obst->obstType = 5;
            obst->rotation = 0;
            break;
        }
    }
}

static bool canRotate(uint32_t board[16], const Obstacle* obst, const Coordinate nextPieces[], bool spawning) {
    for (uint8_t i = 0; i < obst->count; ++i) {
        const int nx = nextPieces[i].x;
        const int ny = nextPieces[i].y;

        if (nx < 0 || nx > MAX_X || ny < 0 || (!spawning && ny > MAX_Y)) {
            return false;
        }

        if (!isOwnPiece(obst, &nextPieces[i]) && getPixel(board, &nextPieces[i])) {
            return false;
        }
    }

    return true;
}

bool rotateObstacle(LedControl lcs[2], uint32_t board[16], Obstacle* obst, bool spawning) {
    if (!obst || obst->count == 0 || obst->obstType == 2) {
        return false;
    }

    Coordinate nextPieces[5];
    for (uint8_t i = 0; i < obst->count; ++i) {
        nextPieces[i] = obst->pieces[i];
    }

    const uint8_t nextRot = static_cast<uint8_t>((obst->rotation + 1) % 4);

    switch (obst->obstType) {
        case 0: {
            if (obst->rotation == 0) {
                nextPieces[0].x--; nextPieces[0].y--;
                nextPieces[2].x++; nextPieces[2].y++;
                nextPieces[3].y += 2;
            } else if (obst->rotation == 1) {
                nextPieces[0].x++; nextPieces[0].y--;
                nextPieces[2].x--; nextPieces[2].y++;
                nextPieces[3].x -= 2;
            } else if (obst->rotation == 2) {
                nextPieces[0].x++; nextPieces[0].y++;
                nextPieces[2].x--; nextPieces[2].y--;
                nextPieces[3].y -= 2;
            } else {
                nextPieces[0].x--; nextPieces[0].y++;
                nextPieces[2].x++; nextPieces[2].y--;
                nextPieces[3].x += 2;
            }
            break;
        }
        case 1: {
            if (obst->rotation == 0) {
                nextPieces[0].x--; nextPieces[0].y--;
                nextPieces[2].x++; nextPieces[2].y++;
                nextPieces[3].x += 2;
            } else if (obst->rotation == 1) {
                nextPieces[0].x++; nextPieces[0].y--;
                nextPieces[2].x--; nextPieces[2].y++;
                nextPieces[3].y += 2;
            } else if (obst->rotation == 2) {
                nextPieces[0].x++; nextPieces[0].y++;
                nextPieces[2].x--; nextPieces[2].y--;
                nextPieces[3].x -= 2;
            } else {
                nextPieces[0].x--; nextPieces[0].y++;
                nextPieces[2].x++; nextPieces[2].y--;
                nextPieces[3].y -= 2;
            }
            break;
        }
        case 3: {
            if (obst->rotation == 0) {
                nextPieces[0].x++; nextPieces[0].y--;
                nextPieces[2].x++; nextPieces[2].y++;
                nextPieces[3].x--; nextPieces[3].y++;
            } else if (obst->rotation == 1) {
                nextPieces[0].x++; nextPieces[0].y++;
                nextPieces[2].x--; nextPieces[2].y++;
                nextPieces[3].x--; nextPieces[3].y--;
            } else if (obst->rotation == 2) {
                nextPieces[0].x--; nextPieces[0].y++;
                nextPieces[2].x--; nextPieces[2].y--;
                nextPieces[3].x++; nextPieces[3].y--;
            } else {
                nextPieces[0].x--; nextPieces[0].y--;
                nextPieces[2].x++; nextPieces[2].y--;
                nextPieces[3].x++; nextPieces[3].y++;
            }
            break;
        }
        case 4: {
            if (obst->rotation == 0) {
                nextPieces[0].x++; nextPieces[0].y--;
                nextPieces[2].x--; nextPieces[2].y--;
                nextPieces[3].x -= 2;
            } else if (obst->rotation == 1) {
                nextPieces[0].x++; nextPieces[0].y++;
                nextPieces[2].x++; nextPieces[2].y--;
                nextPieces[3].y -= 2;
            } else if (obst->rotation == 2) {
                nextPieces[0].x--; nextPieces[0].y++;
                nextPieces[2].x++; nextPieces[2].y++;
                nextPieces[3].x += 2;
            } else {
                nextPieces[0].x--; nextPieces[0].y--;
                nextPieces[2].x--; nextPieces[2].y++;
                nextPieces[3].y += 2;
            }
            break;
        }
        case 5: {
            if (obst->rotation == 0) {
                nextPieces[0].y -= 2;
                nextPieces[1].x--; nextPieces[1].y--;
                nextPieces[3].x--; nextPieces[3].y++;
            } else if (obst->rotation == 1) {
                nextPieces[0].x += 2;
                nextPieces[1].x++; nextPieces[1].y--;
                nextPieces[3].x--; nextPieces[3].y--;
            } else if (obst->rotation == 2) {
                nextPieces[0].y += 2;
                nextPieces[1].x++; nextPieces[1].y++;
                nextPieces[3].x++; nextPieces[3].y--;
            } else {
                nextPieces[0].x -= 2;
                nextPieces[1].x--; nextPieces[1].y++;
                nextPieces[3].x++; nextPieces[3].y++;
            }
            break;
        }
        default:
            return false;
    }

    if (!canRotate(board, obst, nextPieces, spawning)) {
        return false;
    }

    for (uint8_t i = 0; i < obst->count; ++i) {
        setPixel(board, &obst->pieces[i], false);
    }
    for (uint8_t i = 0; i < obst->count; ++i) {
        obst->pieces[i] = nextPieces[i];
        setPixel(board, &obst->pieces[i], true);
    }
    obst->rotation = nextRot;

    flushBuffer(lcs, board);
    return true;
}