#include <raylib.h>
#include <raymath.h>
#include "collision.h"
#include "types.h"

/* XXX: Hardcoded positions */
void check_fence_collision(Camera3D *camera) {
    if (camera->position.x < -15.5f) camera->position.x = -15.5f;
    if (camera->position.x > 15.5f ) camera->position.x = 15.5f;
    if (camera->position.z < -15.5f) camera->position.z = -15.5f;
    if (camera->position.z > 15.5f ) camera->position.z = 15.5f;
}

void check_cube_fence_collision(MeowCube *cube) {
    if (cube->position.y < 2.0f) {
        if (cube->position.x < -15.5f) {
            cube->position.x = -15.5f;
            cube->velocity = Vector3Zero();
        } if (cube->position.x > 15.5f ) {
            cube->position.x = 15.5f;
            cube->velocity = Vector3Zero();
        } if (cube->position.z < -15.5f) {
            cube->position.z = -15.5f;
            cube->velocity = Vector3Zero();
        } if (cube->position.z > 15.5f ) {
            cube->position.z = 15.5f;
            cube->velocity = Vector3Zero();
        } if (cube->position.y < 0.5f) {
            cube->position.y = 0.5f;
            cube->velocity = Vector3Zero();
        }
    }
}

void check_cat_collision(MeowCube *cube, Vector3 cat_position, Player *player) {
    if (CheckCollisionSpheres(cube->position, 0.5f, cat_position, 0.8f)) { 
        cube->velocity = Vector3Zero();
        if (!cube->hit) {
            cube->hit = true;
            player->koins += 4;
        }
    }
}
