#pragma once

#include <raylib.h>
#include <animation.h>
#include <memory>
#include <bar.h>
#include <string>

struct Entity : Drawable
{
    bool is_player;

    std::vector<Texture2D> images{};
    std::vector<std::unique_ptr<Animation>> animations{};

    Entity *opponent;
    int image_index = 0;
    bool is_shown = true;
    bool is_attacking = false;
    std::unique_ptr<Bar> hp_bar;
    std::unique_ptr<Bar> as_bar;

    Entity(bool player, std::string image_folder);

    void set_opponent(Entity *opp);

    std::unique_ptr<Animation> charge_attack();

    std::unique_ptr<Animation> move_attack();

    std::unique_ptr<Animation> slash();

    std::unique_ptr<Animation> attack();

    std::unique_ptr<Animation> blink();

    void draw() override;
    
    void update_image();

    static unsigned random_number(unsigned range);
};
