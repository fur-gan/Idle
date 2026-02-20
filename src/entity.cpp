#include <entity.h>
#include <ctime>

Entity::Entity(bool player, std::string image_folder)
    : Drawable(Vector2{
          player ? PLAYER_X : ENEMY_X,
          player ? PLAYER_Y : ENEMY_Y}),
      is_player(player)
{
    images.push_back(LoadTexture((image_folder + "/healthy.png").c_str()));
    images.push_back(LoadTexture((image_folder + "/less_healthy.png").c_str()));
    images.push_back(LoadTexture((image_folder + "/hurt.png").c_str()));
    images.push_back(LoadTexture((image_folder + "/hurt_badly.png").c_str()));

    if (is_player)
    {
        hp_bar = std::make_unique<Bar>(Vector2{PLAYER_HP_X, PLAYER_HP_Y}, 100, 100, BAR_WIDTH, BAR_HEIGHT, GREEN);
        as_bar = std::make_unique<Bar>(Vector2{PLAYER_AS_X, PLAYER_AS_Y}, 0, 100, BAR_WIDTH, BAR_HEIGHT, BLUE);
    }
    else
    {
        hp_bar = std::make_unique<Bar>(Vector2{ENEMY_HP_X, ENEMY_HP_Y}, 100, 100, BAR_WIDTH, BAR_HEIGHT, GREEN);
        as_bar = std::make_unique<Bar>(Vector2{ENEMY_AS_X, ENEMY_AS_Y}, 0, 100, BAR_WIDTH, BAR_HEIGHT, BLUE);
    }
}

void Entity::set_opponent(Entity *opp)
{
    opponent = opp;
}

std::unique_ptr<Animation> Entity::charge_attack()
{
    /** @todo Attack speed */
    auto animation = std::make_unique<Animation1D>(as_bar->current, as_bar->maximum, 1000);
    animation->next = [this]()
    {
        is_attacking = true;
        return move_attack();
    };
    return animation;
}

std::unique_ptr<Animation> Entity::move_attack()
{
    float direction = is_player ? -1.0f : 1.0f;

    auto animation = std::make_unique<Animation1D>(
        position.y,
        position.y + (is_attacking ? ATTACK_MOVE_PX * direction : -ATTACK_MOVE_PX * direction),
        ATTACK_MOVE_MS);

    animation->next = [this]()
    {
        if (is_attacking)
        {
            is_attacking = false;
            return slash();
        }

        is_attacking = true;
        return charge_attack();
    };

    return animation;
}

std::unique_ptr<Animation> Entity::slash()
{
    auto animation = std::make_unique<AnimationSlash>(this, 300);
    animation->next = [this]()
    {
        return blink();
    };
    return animation;
}

std::unique_ptr<Animation> Entity::attack()
{
    auto animation = std::make_unique<Animation1D>(
        hp_bar->current,
        hp_bar->current - random_number(50),
        ATTACK_MOVE_MS);
    animation->next = [this]()
    {
        update_image();
        return move_attack();
    };
    return animation;
}

std::unique_ptr<Animation> Entity::blink()
{
    auto animation = std::make_unique<AnimationBlink>(this, 500);
    animation->next = [this]()
    {
        as_bar->current = 0;
        return attack();
    };
    return animation;
}

void Entity::draw()
{
    hp_bar->draw();
    as_bar->draw();
    if (is_shown)
    {
        DrawTextureEx(images[image_index],
                      position,
                      0.0f,
                      (float)IMAGE_WIDTH / images[image_index].width,
                      WHITE);
    }
}

void Entity::update_image()
{
    float percentage = hp_bar->current / hp_bar->maximum;
    if (percentage >= 0.75)
        image_index = 0;
    else if (percentage >= 0.50)
        image_index = 1;
    else if (percentage >= 0.25)
        image_index = 2;
    else
        image_index = 3;
}


unsigned Entity::random_number(unsigned range)
{
    return std::rand() % range; // simple and works for your use case
}
