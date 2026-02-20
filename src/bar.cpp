#include <bar.h>

Bar::Bar(Vector2 position,
         float cur,
         float max,
         float wb,
         float hb,
         Color col)
    : Drawable(position),
      current(cur),
      maximum(max),
      border_width(wb),
      border_height(hb),
      color(col)
{
    width = border_width * (current / maximum);
    height = border_height;
}

void Bar::draw()
{
    width = border_width * (current / maximum);
    DrawRectangle(position.x, position.y, width, height, color);
    DrawRectangleLines(position.x, position.y, border_width, border_height, BLACK);
}
