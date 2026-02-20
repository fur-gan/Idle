#pragma once

// Default window offset
constexpr int OFFSET = 50;

// Window size
constexpr int WINDOW_WIDTH = 800;
constexpr int WINDOW_HEIGHT = 600;

// Image size
constexpr int IMAGE_WIDTH = 150;
constexpr int IMAGE_HEIGHT = 150;

// HP/Attack speed bar size
constexpr int BAR_WIDTH = 150;
constexpr int BAR_HEIGHT = 30;

// Player position
constexpr float PLAYER_X = (WINDOW_WIDTH - IMAGE_WIDTH) / 2;
constexpr float PLAYER_Y = WINDOW_HEIGHT - IMAGE_HEIGHT - OFFSET;

// Player attack speed bar position
constexpr float PLAYER_AS_X = OFFSET;
constexpr float PLAYER_AS_Y = WINDOW_HEIGHT - OFFSET;

// Player attack hp bar position
constexpr float PLAYER_HP_X = OFFSET;
constexpr float PLAYER_HP_Y = PLAYER_AS_Y - OFFSET;

// Enemy position
constexpr float ENEMY_X = PLAYER_X;
constexpr float ENEMY_Y = OFFSET;

// Enemy attack hp bar position
constexpr float ENEMY_HP_X = OFFSET;
constexpr float ENEMY_HP_Y = OFFSET;

// Enemy attack speed bar position
constexpr float ENEMY_AS_X = OFFSET;
constexpr float ENEMY_AS_Y = ENEMY_HP_Y + OFFSET;

constexpr int FONT_SIZE = 40;

constexpr int ATTACK_MOVE_MS = 300;
constexpr int ATTACK_MOVE_PX = 20;

enum Direction
{
    TOP_TO_BOTTOM,
    BOTTOM_TO_TOP,
    LEFT_TO_RIGHT,
    RIGHT_TO_LEFT
};

enum Game
{
    ONGOING,
    ROUND_TRANSITION,
    WIN,
    LOSE
};
