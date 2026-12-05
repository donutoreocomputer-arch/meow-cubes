#ifndef RENDER_H
#define RENDER_H

static Model kitty;
static Model grass;
static Model fence;
static Texture2D shop;

void RenderInit();
void RenderEnd();
void Render3D(Camera3D camera, Vector3 cat_position, MeowCube *the_default);
void Render2D(const char *title, Player *player);

#endif
