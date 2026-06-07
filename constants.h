#pragma once

namespace constants {
    #define FLOOR_COLOR "#0A617C"
    #define WALL_COLOR "#054355"
    #define GATE_COLOR "#869AA1"
    #define SMALLER_POINT_IMG ":/images/smaller_point.png"
    #define BIGGER_POINT_IMG ":/images/bigger_point.png"
    #define GREEN_GHOST_PATH ":images/green.png"
    #define CATCHABLE_PIC_PATH ":/images/catchable"

    constexpr int WINDOW_WIDTH = 1000;
    constexpr int WINDOW_HEIGHT = 700;

    constexpr int BOARD_WIDTH = 30;
    constexpr int BOARD_HEIGHT = 20;

    constexpr int TILE_SIZE = 30;

    constexpr int LEFT_GATE_X = TILE_SIZE * 14;
    constexpr int RIGHT_GATE_X = LEFT_GATE_X + TILE_SIZE;
    constexpr int GATE_Y = TILE_SIZE * 7;

    constexpr int BIGGER_VALUE = 50;
    constexpr int SMALLER_VALUE = 10;
    constexpr int GHOST_VALUE = 100;

    constexpr int CATCHABLE_TIMER = 10000;
    constexpr int COLLISION_CHECK_TIMER = 50;

    constexpr int PLAYER_STEP = 3;
    constexpr int FAST_GHOST_STEP = 4;
    constexpr int SLOW_GHOST_STEP = 2;
    constexpr int ANIMATION_SPEED = 150;
    constexpr int MOVING_TIMER = 30;
}
