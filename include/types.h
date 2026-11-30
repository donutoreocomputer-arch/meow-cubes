#ifndef TYPES_H
#define TYPES_H
#include <raylib.h>

#define SCREEN_X GetScreenWidth()
#define SCREEN_Y GetScreenHeight()

typedef struct {
    char *model;
    bool hit;
    bool held;
    Vector3 position;
    Vector3 velocity; /* Fiziks! */
} MeowCube;

typedef struct {
    int koins;
    Camera3D camera;
} Player;

#endif
