#include <animation.h>
#include <entity.h>

// ----------------------------------------------------
// Animation base static runner
// ----------------------------------------------------

void Animation::animate(float dtMs)
{
    for (size_t i = 0; i < animations.size();)
    {
        bool isDone = animations[i]->update(dtMs);

        if (isDone)
        {
            if (animations[i]->next != nullptr)
                animations.push_back(animations[i]->next());

            animations.erase(animations.begin() + i);
        }
        else
        {
            ++i;
        }
    }
}

// ----------------------------------------------------
// AnimationSlash
// ----------------------------------------------------
AnimationSlash::AnimationSlash(Entity *e, float dMs)
    : entity(e), totalDurationMs(dMs)
{
    slashDurationMs = totalDurationMs / 4;
}

bool AnimationSlash::update(float dtMs)
{
    totalMs += dtMs;

    if (totalMs >= totalDurationMs)
        return true;  // slash done

    // Progress 0 → 1
    float t = totalMs / totalDurationMs;
    if (t > 1.0f) t = 1.0f;

    // Bottom-left of the target
    float x0 = entity->opponent->position.x;
    float y0 = entity->opponent->position.y + IMAGE_HEIGHT;

    // End point moves along the diagonal
    float x1 = x0 + IMAGE_WIDTH * t;
    float y1 = y0 - IMAGE_HEIGHT * t;

    // Draw slash
    DrawLineEx(Vector2{x0, y0}, Vector2{x1, y1}, 10, BLACK);
    DrawLineEx(Vector2{x0, y0}, Vector2{x1, y1}, 7, RED);
    return false;
}

// ----------------------------------------------------
// AnimationBlink
// ----------------------------------------------------

AnimationBlink::AnimationBlink(Entity *e, float dMs)
    : entity(e)
{
    totalDurationMs = dMs;
    blinkDurationMs = totalDurationMs / 4;
}

bool AnimationBlink::update(float dtMs)
{
    totalMs += dtMs;
    blinkMs += dtMs;

    if (totalMs >= totalDurationMs)
    {
        entity->is_shown = true;
        return true;
    }

    if (blinkMs >= blinkDurationMs)
    {
        entity->is_shown = !entity->is_shown;
        blinkMs = 0.0f;
    }
    return false;
}

// ----------------------------------------------------
// Animation1D
// ----------------------------------------------------

Animation1D::Animation1D(float &s, float e, float dMs)
    : value(s), start(s), end(e)
{
    durationMs = dMs;
}

bool Animation1D::update(float dtMs)
{
    elapsed += dtMs;

    float t = elapsed / durationMs;
    if (t > 1.0f)
        t = 1.0f;

    value = start + (end - start) * t;

    return elapsed >= durationMs;
}

// ----------------------------------------------------
// Animation2D
// ----------------------------------------------------

Animation2D::Animation2D(Vector2 &v, Vector2 e, float dMs)
    : value(v), start(v), end(e)
{
    durationMs = dMs;
}

bool Animation2D::update(float dtMs)
{
    elapsed += dtMs;

    float t = elapsed / durationMs;
    if (t > 1.0f)
        t = 1.0f;

    value.x = start.x + (end.x - start.x) * t;
    value.y = start.y + (end.y - start.y) * t;

    return elapsed >= durationMs;
}

// ----------------------------------------------------
// AnimationText
// ----------------------------------------------------

AnimationText::AnimationText(const char *t, Direction dir, float dMs)
    : text(t), direction(dir)
{
    durationMs = dMs;
    text_width = MeasureText(text, FONT_SIZE);

    if (direction == LEFT_TO_RIGHT)
    {
        start = -text_width;
        end = WINDOW_WIDTH;
    }
    else if (direction == RIGHT_TO_LEFT)
    {
        start = WINDOW_WIDTH;
        end = -text_width;
    }
}

bool AnimationText::update(float dtMs)
{
    elapsed += dtMs;

    float t = elapsed / durationMs;
    if (t > 1.0f)
        t = 1.0f;

    value = start + (end - start) * t;

    /** @todo use direction to float */
    DrawText(text,
            value,
            WINDOW_HEIGHT / 2,
            FONT_SIZE,
            BLACK);

    return elapsed >= durationMs;
}