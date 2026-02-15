#include <raylib.h>
#include <animation.h>
#include <memory>
#include <string.h>
#include <bar.h>

struct Images
{
    Texture2D healthy;
    Texture2D less_healthy;
    Texture2D hurt;
    Texture2D badly_hurt;
};

struct Entity : Drawable
{
    float hp;
    // float attack;
    float health_points = 100;
    float attack_speed = 0.5;

    const float w = 150;
    const float h = 150;
    const float x = (WINDOW_WIDTH - w) / 2;
    float y = WINDOW_HEIGHT - h;
    const float offset = 30;
    Images images;

    std::unique_ptr<Bar> hpBar = std::make_unique<Bar>(
        health_points,
        health_points,
        30,
        WINDOW_HEIGHT - h - 30,
        w,
        h,
        GREEN);
    // Bar attack_speed_bar{0, 100, offset, (isPlayer ? WINDOW_HEIGHT - h + 10 : offset), w, 30, BLUE};

    // std::unique_ptr<Animation1D> charge_attack()
    // {
    //     return std::make_unique<Animation1D>(attack_speed_bar.cur, attack_speed_bar.cur, attack_speed_bar.max, 1000 * attack_speed);
    // }

    virtual std::unique_ptr<Animation1D> move_attack() = 0;
    // {
    //     return std::make_unique<Animation1D>(y, y, y - (isPlayer ? -50 : 50), 2000);
    // }

    void draw() override
    {
        // hpBar.draw();
        // asBar.draw();
        // DrawTexture(getImage_(), x, y, WHITE);
    }
};
