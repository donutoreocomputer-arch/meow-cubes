#ifndef RENDER_H
#define RENDER_H

void Render3D(Camera3D camera, Model kitty, Model grass, Model fence,
              Vector3 cat_position, MeowCube *the_default);

void Render2D(const char *title, Player *player);

#endif
