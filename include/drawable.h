#pragma once

#include <raylib.h>

struct Drawable
{
    Vector2 position;

    Drawable(Vector2 pos);

    virtual void draw() = 0;
};
