#pragma once

#include <functional>
#include <memory>
#include <vector>
#include <raylib.h>
#include <common.h>

// Forward declaration to avoid circular dependency
struct Entity;

struct Animation
{
    inline static std::vector<std::unique_ptr<Animation>> animations;

    float durationMs = 0.0f;
    float elapsed = 0.0f;

    std::function<std::unique_ptr<Animation>()> next = nullptr;

    virtual bool update(float dtMs) = 0;

    static void animate(float dtMs);
};

// ---------------------------------------------

struct AnimationSlash : Animation
{
    Entity *entity;
    float totalDurationMs;
    float slashDurationMs;
    float totalMs = 0.0f;
    float slashMs = 0.0f;

    AnimationSlash(Entity *e, float dMs);

    bool update(float dtMs) override;
};

// ---------------------------------------------

struct AnimationBlink : Animation
{
    Entity *entity;
    float totalDurationMs;
    float blinkDurationMs;
    float totalMs = 0.0f;
    float blinkMs = 0.0f;

    AnimationBlink(Entity *e, float dMs);

    bool update(float dtMs) override;
};

// ---------------------------------------------

struct Animation1D : Animation
{
    float &value;
    float start;
    float end;

    Animation1D(float &s, float e, float dMs);

    bool update(float dtMs) override;
};

// ---------------------------------------------

struct Animation2D : Animation
{
    Vector2 &value;
    Vector2 start;
    Vector2 end;

    Animation2D(Vector2 &v, Vector2 e, float dMs);

    bool update(float dtMs) override;
};

struct AnimationText : Animation
{
    float value;
    float start;
    float end;
    const char *text;
    Direction direction;
    int text_width;

    AnimationText(const char *t, Direction dir, float dMs);

    bool update(float dtMs) override;
};