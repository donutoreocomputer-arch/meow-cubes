#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdio.h>
#include "collision.h"
#include "types.h"
#include "render.h"

/*
 * Meow Cubes - A game where the main objective it to throw cubes at cats.
 * Copyright (c) 2026 Donut Oreo Computer
 *
 * This software is licensed under the GNU General Public License v3; You can
 * edit, modify or distribute this source code. Check the LICENSE file for
 * more information.
 */

void throw_meowcube(MeowCube *cube, Vector3 direction, float force) {
    cube->velocity = Vector3Scale(direction, force);
    cube->hit = false;
}

void update_meowcube(MeowCube *cube, Vector3 cat_position, Player *player) {
    cube->position = Vector3Add(cube->position,
                                Vector3Scale(cube->velocity, GetFrameTime()));
    
    check_cat_collision(cube, cat_position, player);
    check_cube_fence_collision(cube);
}

int main(void) {
    InitWindow(1920, 1080, "Meow Cubes");
    SetTargetFPS(120); /* Do not remove, except if you want coil whine. */
    DisableCursor();

    /* Initialize variables */
    char *title = "Meow Cubes v0";
    Vector3 cat_position = { 0.0f, 0.0f, 0.0f };
    Model kitty = LoadModel("assets/animal-cat.glb");
    Model grass = LoadModel("assets/grass.glb");
    Model fence = LoadModel("assets/fence.glb");

    MeowCube the_default = {
        .model = "5-Year-Old Sister's cube",
        .hit = false,
        .held = false,
        .position = { -2.0f, 1.0f, 0.0f },
        .velocity = { 0.0f, 0.0f, 0.0f }
    };
    
    /* Set up camera */
    Camera3D camera   = { 0 };
    camera.position   = (Vector3){ -2.0f, 1.0f, 2.0f };
    camera.target     = (Vector3){ 0.0f, 0.0f, 0.0f };
    camera.up         = (Vector3){ 0.0f, 1.0f, 0.0f };
    camera.fovy       = 45.0f;
    camera.projection = CAMERA_PERSPECTIVE;
    Player player = {
        .camera = camera, /* Use main camera */
        .koins = 0
    };

    /* Main loop */
    while (!WindowShouldClose()) {
        UpdateCamera(&camera, CAMERA_FIRST_PERSON);
        check_fence_collision(&camera);
        BeginDrawing();
        ClearBackground(DARKGRAY);
        if (the_default.held == true) {
            Vector3 direction = Vector3Subtract(camera.target,camera.position);
            direction = Vector3Normalize(direction);
            Vector3 offset = Vector3Scale(direction, 2.0f); 
            the_default.position = Vector3Add(camera.position, offset);

            if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
                throw_meowcube(&the_default, direction, 10.0f);
                the_default.held = false;
            }
        } else {
            update_meowcube(&the_default, cat_position, &player);

            if (IsKeyPressed(KEY_E) && Vector3Distance(the_default.position, camera.position) <= 2.0f) {
                    the_default.held = true;
            }
        }

        Render3D(camera, kitty, grass, fence, cat_position, &the_default);
        Render2D(title, &player);
    }

    UnloadModel(kitty);
    UnloadModel(grass);
    UnloadModel(fence);
    CloseWindow();
    return 0;
}
