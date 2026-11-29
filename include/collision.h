#ifndef COLLISION_H
#define COLLISION_H
#include <raylib.h>
#include "types.h"

void check_fence_collision(Camera3D *camera);
void check_cat_collision(MeowCube *cube, Vector3 cat_position, Player *player);
void check_cube_fence_collision(MeowCube *cube);

#endif
