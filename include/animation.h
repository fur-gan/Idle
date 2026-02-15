#pragma once

#include <raylib.h>
#include <vector>
#include <memory>

struct Animation
{
    inline static std::vector<std::unique_ptr<Animation>> animations;
    float durationMs;
    float elapsed = 0.0f;

    virtual ~Animation() = default;
    virtual bool update(float dtMs) = 0;

    static void animate(float dtMs)
    {
        for (size_t i = 0; i < animations.size();)
        {
            bool isDone = animations[i]->update(dtMs);
            if (isDone)
                animations.erase(animations.begin() + i);
            else
                ++i;
        }
    }
};

struct Animation1D : Animation
{
    float &value, start, end;

    Animation1D(float &s, float e, float d)
        : value(s), start(s), end(e)
    {
        durationMs = d;
    }

    bool update(float dtMs) override
    {
        elapsed += dtMs;
        float t = elapsed / durationMs;
        if (t > 1.0f)
            t = 1.0f;
        value = start + (end - start) * t;

        return elapsed >= durationMs;
    }
};

struct Animation2D : Animation
{
    Vector2 &value;
    Vector2 start;
    Vector2 end;

    Animation2D(Vector2 &v, Vector2 e, float d)
        : value(v), start(v), end(e)
    {
        durationMs = d;
    }

    bool update(float dtMs) override
    {
        elapsed += dtMs;
        float t = elapsed / durationMs;
        if (t > 1.0f)
            t = 1.0f;

        value = {
            start.x + (end.x - start.x) * t,
            start.y + (end.y - start.y) * t};

        return t >= 1.0f;
    }
};
