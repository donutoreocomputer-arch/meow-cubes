#include <raylib.h>
#include <stdio.h>
#include "types.h"
#include "render.h"

void RenderInit(void) {
    kitty = LoadModel("assets/kitty.glb");
    grass = LoadModel("assets/grass.glb");
    fence = LoadModel("assets/fence.glb");
    shop = LoadTexture("assets/textures/shop.png");
}

void RenderEnd(void) {
    UnloadModel(kitty); 
    UnloadModel(grass);
    UnloadModel(fence);
    UnloadTexture(shop);
}

void Render3D(Camera3D camera, Vector3 cat_position, MeowCube *the_default) {
    BeginMode3D(camera);

    DrawModel(kitty, cat_position, 1.0f, RAYWHITE);
    DrawModel(grass, (Vector3){0.0f, 0.0f, 0.0f}, 32.0f, RAYWHITE);
    DrawCube(the_default->position, 1.0f, 1.0f, 1.0f, VIOLET);
    for (int i = -16; i <= 16; i++) {
        DrawModel(fence, (Vector3){i, 0, -16}, 1, RAYWHITE);
        DrawModel(fence, (Vector3){i, 0, 16}, 1, RAYWHITE);
        DrawModelEx(fence,(Vector3){-16, 0, i}, (Vector3){0, 1, 0}, 90,
                    (Vector3){1, 1, 1}, RAYWHITE);

        DrawModelEx(fence, (Vector3){16, 0, i}, (Vector3){0, 1, 0}, 90,
                    (Vector3){1, 1, 1}, RAYWHITE);
    }
    
    EndMode3D();
}

void Render2D(const char *title, Player *player) {
    BeginDrawing();
    char koins_txt[64];
    snprintf(koins_txt, 64, "Koins: %d", player->koins);
    int title_width = MeasureText(title, 32);

    DrawText(title, (SCREEN_X - title_width) / 2, 10, 32, RAYWHITE);
    DrawText(koins_txt, 20, 50, 24, GOLD);
    DrawTexture(shop, 10, SCREEN_Y - shop.height, RAYWHITE);
    DrawFPS(10, 10);

    EndDrawing();
}
