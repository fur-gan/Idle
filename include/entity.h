#include <raylib.h>
#include <animation.h>
#include <memory>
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
    std::unique_ptr<Bar> hpBar = std::make_unique<Bar>(
        100,
        100,
        50,
        200,
        250,
        50,
        GREEN);

    std::unique_ptr<Bar> asBar = std::make_unique<Bar>(
        1,
        100,
        50,
        300,
        250,
        50,
        BLUE);

    std::unique_ptr<Animation1D> charge_attack()
    {
        return std::make_unique<Animation1D>(asBar->current, asBar->maximum, 3000);
    }

    // std::unique_ptr<Animation1D> move_attack()
    // {
    //     return std::make_unique<Animation1D>(y, y, y - (isPlayer ? -50 : 50), 2000);
    // }

    void draw() override
    {
        hpBar->draw();
        asBar->draw();
        // DrawTexture(getImage_(), x, y, WHITE);
    }
};
