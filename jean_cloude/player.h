#include <raylib.h>
#include <string.h>
#include <memory>
#include <bar.h>
#include <animation.h>
#include <entity.h>

class Player : public Entity
{
public:
    Player(bool isP, float atk, float as, Images i) : attack(atk), attack_speed(as), images(i)
    {
    }

    std::unique_ptr<Animation1D> charge_attack()
    {
        return std::make_unique<Animation1D>(asBar.cur, asBar.cur, asBar.max, 1000 * attack_speed);
    }

    std::unique_ptr<Animation1D> move_attack()
    {
        return std::make_unique<Animation1D>(y, y, y + 50, 2000);
    }

    void change_hp()
    {
    }

    void draw() override
    {
        hpBar.draw();
        asBar.draw();
        // DrawTexture(getImage_(), x, y, WHITE);
    }

private:
    float attack;
    float attack_speed;

    const float w = 150;
    const float h = 150;
    const float x = (WINDOW_WIDTH - w) / 2;
    float y = WINDOW_HEIGHT - h;
    const float offset = 30;
    Images images;

    Bar hpBar{100, 100, offset, WINDOW_HEIGHT - h - offset, w, 30, GREEN};
    Bar asBar{0, 100, offset, WINDOW_HEIGHT - h + 10, w, 30, BLUE};

    Texture2D getImage_()
    {
        float percentage = hpBar.getPercent();
        if (percentage >= 0.75)
            return images.healthy;
        else if (percentage >= 0.50)
            return images.less_healthy;
        else if (percentage >= 0.25)
            return images.hurt;
        else
            return images.badly_hurt;
    }
};
