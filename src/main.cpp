#include <raylib.h>
#include <common.h>
#include <animation.h>
#include <entity.h>
#include <vector>

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Image Example");

    SetTargetFPS(60);

    auto player = std::make_unique<Entity>();

    Animation::animations.push_back(player->charge_attack());

    while (!WindowShouldClose())
    {
        float dtMs = GetFrameTime() * 1000;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        player->draw();

        Animation::animate(dtMs);

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
