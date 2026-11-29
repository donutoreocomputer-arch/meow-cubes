#ifndef TYPES_H
#define TYPES_H
#include <raylib.h>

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
