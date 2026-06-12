#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <string>
#include "app.h"

void setupGL(int w, int h);
void drawRect(float x, float y, float w, float h, float r, float g, float b);
void drawText(TTF_Font* font, const std::string &text, int x, int y);
void drawMesh(const struct Mesh &m, float vx, float vy, float vz);
