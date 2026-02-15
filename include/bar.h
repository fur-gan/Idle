#include <raylib.h>
#include "drawable.h"
#include "common.h"

struct Bar : public Drawable
{
    float current, maximum, xPos, yPos, width, height;
    const float xBorder, yBorder, wBorder, hBorder;
    const Color color;
    const short border = 2;

    Bar(float cur, float max, float xb, float yb, float wb, float hb, Color col)
        : current(cur), maximum(max), xBorder(xb), yBorder(yb), wBorder(wb), hBorder(hb), color(col)
    {
        xPos = xBorder + border;
        yPos = yBorder + border;
        width = (wBorder - (border * 2)) * (current / maximum);
        height = hBorder - (border * 2);
    }

    void draw() override
    {
        width = (wBorder - (border * 2)) * (current / maximum);
        DrawRectangle(xBorder, yBorder, wBorder, hBorder, BLACK);
        DrawRectangle(xPos, yPos, width, height, color);
    }

    // Texture2D getImage_()
    // {
    //     float percentage = cur / max;
    //     if (percentage >= 0.75)
    //         return images.healthy;
    //     else if (percentage >= 0.50)
    //         return images.less_healthy;
    //     else if (percentage >= 0.25)
    //         return images.hurt;
    //     else
    //         return images.badly_hurt;
    // }
};
