#include <Arduino.h>
#include <LedControl.h>
#include "joystick/Joystick.hpp"
#include "display/Display.hpp"
#include "obstacle/Obstacle.hpp"
#include "gameState/GameState.hpp"

static constexpr uint8_t jsXPin = A0;
static constexpr uint8_t jsYPin = A1;
static constexpr uint8_t jsBtnPin = A2;
static constexpr uint8_t menuBtnPin = A3;
static constexpr uint8_t rotateBtnPin = A4;

static constexpr uint8_t dataInPin1 = 11;
static constexpr uint8_t csPin1 = 10;
static constexpr uint8_t dataInPin2 = 9;
static constexpr uint8_t csPin2 = 8;
static constexpr uint8_t clkPin = 13;

static constexpr uint8_t NUM_DEVICES = 4;
static constexpr uint8_t LC_COUNT = 2;

static LedControl lcs[LC_COUNT] = {
    LedControl(dataInPin1, clkPin, csPin1, NUM_DEVICES),
    LedControl(dataInPin2, clkPin, csPin2, NUM_DEVICES)
};

static uint32_t board[16] = {
    0UL, 0UL, 0UL, 0UL,
    0UL, 0UL, 0UL, 0UL,
    0UL, 0UL, 0UL, 0UL,
    0UL, 0UL, 0UL, 0UL
};

static uint8_t delayTime = 25;
static GameState gameState = Playing;
static Obstacle curObst = { {}, 0, 0, 0};

void setup() {
    randomSeed(analogRead(A5));

    for (int lcNum = 0; lcNum < LC_COUNT; ++lcNum) {
        for (int displayNum = 0; displayNum < NUM_DEVICES; ++displayNum) {
            lcs[lcNum].shutdown(displayNum, false);
            lcs[lcNum].setIntensity(displayNum, 4);
            lcs[lcNum].clearDisplay(displayNum);
        }
    }

    pinMode(jsXPin, INPUT);
    pinMode(jsYPin, INPUT);
    pinMode(jsBtnPin, INPUT);
    pinMode(menuBtnPin, INPUT);
    pinMode(rotateBtnPin, INPUT);

    initObstacle(&curObst);
    flushBuffer(lcs, board);
}

void loop() {
    if (gameState == Playing) {
        if (digitalRead(menuBtnPin)) {
            gameState = Paused;
            flushBuffer(lcs, paused);
            return;
        }

        if (digitalRead(rotateBtnPin)) {
            rotateObstacle(lcs, board, &curObst, true);
        }

        Direction dir = getDirection(jsXPin, jsYPin, jsBtnPin);
        delayTime = dir.dy == -1 ? 25 : 75;
        dir.dy = -1;
        const bool canMove = moveObstacle(lcs, board, &dir, &curObst, true);

        if (!canMove) {
            if (rowContains(board, 31, true)) {
                gameState = Lost;
                flushBuffer(lcs, lost);
                return;
            }

            for (uint8_t rowNum1 = 0; rowNum1 < MAX_Y; ++rowNum1) {
                const bool winRow = rowFullContains(board, rowNum1);

                if (winRow) {
                    setRow(board, rowNum1, false);
                    flushBuffer(lcs, board);
                    delay(delayTime);
                    setRow(board, rowNum1, true);
                    flushBuffer(lcs, board);
                    delay(delayTime);
                    setRow(board, rowNum1, false);
                    flushBuffer(lcs, board);

                    for (uint8_t rowNum2 = rowNum1 + 1; rowNum2 < MAX_Y + 1; ++rowNum2) {
                        if (rowFullContains(board, rowNum2)) {
                            continue;
                        }

                        moveRow(board, rowNum2, rowNum2 - 1);
                    }
                    flushBuffer(lcs, board);
                }
            }

            initObstacle(&curObst);
        }

        delay(delayTime);
    }
    else if (gameState == Paused) {
        const Direction dir = getDirection(jsXPin, jsYPin, jsBtnPin);
        if (dir.dy != 0 || dir.dx != 0) {
            gameState = Playing;
            flushBuffer(lcs,  board);
            delay(delayTime);
        }
    }
    else if (gameState == Lost) {
        const JoystickState state = readJoystick(jsXPin, jsYPin, jsBtnPin);
        if (state.pressed) {
            gameState = Playing;
            clearBuffer(lcs, board);
            delay(delayTime);
        }
    }
}