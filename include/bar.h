#pragma once

#include <raylib.h>
#include "drawable.h"
#include "common.h"

struct Bar : public Drawable
{
    float current;
    float maximum;
    float width;
    float height;
    const float border_width;
    const float border_height;
    const Color color;

    Bar(Vector2 position, float cur, float max, float wb, float hb, Color col);

    void draw() override;
};
