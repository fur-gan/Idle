#include <raylib.h>
#include <common.h>
#include <animation.h>
#include <entity.h>
#include <vector>
#include <ctime>

int main()
{
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "A Tolerated Adventure");
    SetWindowState(FLAG_WINDOW_MAXIMIZED | FLAG_VSYNC_HINT);
    SetTargetFPS(60);
    std::srand(static_cast<unsigned>(std::time(nullptr)));

    Game game = ONGOING;

    auto player = std::make_unique<Entity>(true, "../img/player");

    std::vector<std::unique_ptr<Entity>> enemies;
    enemies.push_back(std::make_unique<Entity>(false, "../img/bob"));
    enemies.push_back(std::make_unique<Entity>(false, "../img/clown"));

    int enemyIndex = 0;
    Entity* enemy = enemies[enemyIndex].get();

    player->set_opponent(enemy);
    enemy->set_opponent(player.get());

    // Start first combat animations
    Animation::animations.push_back(player->charge_attack());
    Animation::animations.push_back(enemy->charge_attack());

    while (!WindowShouldClose())
    {
        float dtMs = GetFrameTime() * 1000;

        BeginDrawing();
        ClearBackground(RAYWHITE);

        player->draw();

        if (enemyIndex < enemies.size())
            enemy->draw();

        if (game != WIN && game != LOSE)
            Animation::animate(dtMs);

        // =========================
        // GAME STATE LOGIC
        // =========================

        if (game == ONGOING)
        {
            // Player dead
            if (player->hp_bar->current <= 0)
            {
                game = LOSE;
            }

            // Enemy defeated
            else if (enemy->hp_bar->current <= 0)
            {
                game = ROUND_TRANSITION;

                // Stop combat animations
                Animation::animations.clear();

                // Show victory text
                Animation::animations.push_back(
                    std::make_unique<AnimationText>(
                        "You live to suffer another day!",
                        LEFT_TO_RIGHT,
                        5000
                    )
                );
            }
        }
        else if (game == ROUND_TRANSITION)
        {
            // Wait until text animation finishes
            if (Animation::animations.empty())
            {
                enemyIndex++;

                if (enemyIndex < enemies.size())
                {
                    enemy = enemies[enemyIndex].get();
                    player->hp_bar->current = player->hp_bar->maximum;
                    player->update_image();

                    player->set_opponent(enemy);
                    enemy->set_opponent(player.get());

                    // Restart combat animations
                    Animation::animations.push_back(player->charge_attack());
                    Animation::animations.push_back(enemy->charge_attack());

                    game = ONGOING;
                }
                else
                {
                    game = WIN;
                }
            }
        }

        // =========================
        // OPTIONAL WIN / LOSE TEXT
        // =========================

        if (game == WIN)
        {
            DrawText("You defeated all enemies!",
                     WINDOW_WIDTH / 2 - 200,
                     WINDOW_HEIGHT / 2,
                     40,
                     DARKGREEN);
        }
        else if (game == LOSE)
        {
            DrawText("You lost!",
                     WINDOW_WIDTH / 2 - 100,
                     WINDOW_HEIGHT / 2,
                     40,
                     RED);
        }

        DrawFPS(10, 10);
        EndDrawing();
    }

    CloseWindow();
    return 0;
}
