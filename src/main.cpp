#include "main.h"

int main(){
    InitWindow(800, 600, "Mech Game");
    SetTargetFPS(60);

    auto map = std::make_unique<MFG::Map::MMap>();
    if (!map->load("assets/maps/map01.txt")) {
        CloseWindow();
        return 1;
    }

    while (!WindowShouldClose()) {
        BeginDrawing();

        ClearBackground({ 20, 20, 22, 255 });
        map->draw();
        DrawFPS(10, 10);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}
