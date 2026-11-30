#include "Display.hpp"

uint32_t paused[16] = {
    0b00000000000000000000000000000000,
    0b00000000000000000000000000000000,
    0b00000000000000000000000000000000,
    0b00000000000000000000000000000000,
    0b01111000111000000000000000000000,
    0b00000101000100000000000000000000,
    0b01111001111100000000000000000000,
    0b00000000000000000000000000000000,
    0b00111101010100000000000000000000,
    0b01010001010100000000000000000000,
    0b00111101111100000000000000000000,
    0b00000000000000000000000000000000,
    0b01110001011100000000000000000000,
    0b01010001010100000000000000000000,
    0b01111101110100000000000000000000,
    0b00000000000000000000000000000000
};

uint32_t lost[16] = {
    0b00000000000000000000000000000000,
    0b00111100011100000000000000000000,
    0b01000010000011000101001000000000,
    0b01000010000000100101001000110110,
    0b01000010000000100101001001001000,
    0b01000010000011000101001001001000,
    0b00111100011100000111110001111110,
    0b00000000000000000000000000000000,
    0b00000000000000000000000000000000,
    0b00001110000111100111111000000000,
    0b01001010001001000010000001010010,
    0b01000010010001000001000001010010,
    0b01000010010001000001000001010010,
    0b01000010001001000010000001010010,
    0b00111100000111100111111001111100,
    0b00000000000000000000000000000000
};

// static uint8_t reverseBuffer(uint8_t b){
//     uint8_t rev = 0;
//     for (uint8_t i = 0; i < 8; i++) {
//         rev = (rev << 1) | (b & 1u);
//         b >>= 1;
//     }
//     return rev;
// }

void flushBuffer(LedControl lc[2], uint32_t board[16]) {
    for (int lcNum = 0; lcNum < 2; ++lcNum) {
        const uint8_t baseRow = lcNum * 8;

        for (int rowNum = 0; rowNum < 8; ++rowNum) {
            const uint32_t rowData = board[15 - (baseRow + rowNum)];

            lc[lcNum].setRow(3, rowNum, static_cast<uint8_t>(rowData >> 0));
            lc[lcNum].setRow(2, rowNum, static_cast<uint8_t>(rowData >> 8));
            lc[lcNum].setRow(1, rowNum, static_cast<uint8_t>(rowData >> 16));
            lc[lcNum].setRow(0, rowNum, static_cast<uint8_t>(rowData >> 24));
        }
    }
}

void setPixel(uint32_t board[16], const Coordinate* coordinate, bool on){
    if (coordinate->x < 0 || coordinate->x > MAX_X ||
        coordinate->y < 0 || coordinate->y > MAX_Y){
        return;
    }

    const uint32_t row = 1UL << (coordinate->y);
    if (on){
        board[15-coordinate->x] |= row;
    }
    else{
        board[15-coordinate->x] &= ~row;
    }
}

bool getPixel(uint32_t board[16], const Coordinate* coordinate){
    if (coordinate->x < 0 || coordinate->x > MAX_X ||
        coordinate->y < 0 || coordinate->y > MAX_Y){
        return false;
    }

    if ((board[15-coordinate->x] & (1UL << coordinate->y)) != 0){
        return true;
    }

    return false;
}

bool rowFullContains(uint32_t board[16], const uint8_t row){
    if (row < 0 || row > 31){
        return false;
    }

    uint32_t contains = 1UL << row;

    for (uint16_t colNum = 0; colNum < MAX_X + 1; ++colNum){
        contains &= (board[colNum] << row);
    }

    return contains;
}

void setRow(uint32_t board[16], const uint8_t rowNum, bool on){
    if (rowNum < 0 || rowNum > 31){
        return;
    }

    for (uint8_t i = 0; i < 16; ++i){
        const uint32_t row = 1UL << rowNum;

        if (on){
            board[i] |= row;
        }
        else{
            board[i] &= ~row;
        }
    }
}

bool rowContains(uint32_t board[16], const uint8_t rowNum, bool status){
    for (uint8_t i = 0; i < 16; ++i){
        Coordinate coord = {i, rowNum};
        const bool value = getPixel(board, &coord);
        if (value == status){
            return true;
        }
    }

    return false;
}

void moveRow(uint32_t board[16], const uint8_t curRow, const uint8_t destRow){
    for (uint8_t i = 0; i < 16; ++i){
        Coordinate coord = {i, curRow};
        const bool value = getPixel(board, &coord);
        setPixel(board, &coord, false);
        coord.y = destRow;
        setPixel(board, &coord, value);
    }
}

void clearBuffer(LedControl lcs[2], uint32_t board[16]) {
    board[0] = 0UL;
    board[1] = 0UL;
    board[2] = 0UL;
    board[3] = 0UL;
    board[4] = 0UL;
    board[5] = 0UL;
    board[6] = 0UL;
    board[7] = 0UL;
    board[8] = 0UL;
    board[9] = 0UL;
    board[10] = 0UL;
    board[11] = 0UL;
    board[12] = 0UL;
    board[13] = 0UL;
    board[14] = 0UL;
    board[15] = 0UL;

    flushBuffer(lcs, board);
}