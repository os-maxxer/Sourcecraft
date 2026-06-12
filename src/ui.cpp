#include "ui.h"
#include "renderer.h"
#include <SDL2/SDL_opengl.h>
#include <GL/gl.h>
#include <string>
#include "mesher.h"

void drawMainMenu(App &app) {
    glClearColor(0.08f, 0.12f, 0.18f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // Title bar
    drawRect(0, 0, app.width, 120, 0.06f, 0.5f, 0.06f);

    // Menu options box
    float boxW = 480, boxH = 240;
    float bx = (app.width - boxW)/2.0f;
    float by = (app.height - boxH)/2.0f;
    drawRect(bx-8, by-8, boxW+16, boxH+16, 0.12f, 0.12f, 0.12f);
    drawRect(bx, by, boxW, boxH, 0.18f,0.18f,0.18f);

    for (size_t i=0;i<app.mainMenu.size();++i) {
        float oy = by + 20 + i*70;
        bool sel = (int)i == app.menuIndex;
        if (sel) drawRect(bx+20, oy, boxW-40, 52, 0.2f, 0.6f, 0.9f);
        else     drawRect(bx+20, oy, boxW-40, 52, 0.25f, 0.25f, 0.25f);
        drawText(app.font, app.mainMenu[i], (int)(bx+40), (int)(oy+12));
    }
}

void drawCreateWorld(App &app) {
    glClearColor(0.05f, 0.05f, 0.08f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawRect(100,100,app.width-200,app.height-200,0.15f,0.15f,0.25f);
}

void drawSelectWorld(App &app) {
    glClearColor(0.06f,0.04f,0.06f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawRect(120,120,app.width-240,app.height-240,0.18f,0.12f,0.15f);
}

void drawLoading(App &app) {
    glClearColor(0.02f,0.02f,0.02f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT);
    drawRect(0, app.height/2 - 30, app.width, 60, 0.2f, 0.4f, 0.8f);
}

void drawPlay(App &app) {
    glClearColor(0.53f,0.81f,0.92f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glEnable(GL_DEPTH_TEST);

    const auto &loaded = app.world.getLoadedChunks();
    for (const auto &entry : loaded) {
        int cx, cz;
        World::unpackKey(entry.first, cx, cz);
        Mesh m = buildChunkMesh(entry.second.data());
        float offsetX = (float)(cx * Chunk::SIZE_X - 8);
        float offsetY = -64.0f;
        float offsetZ = (float)(cz * Chunk::SIZE_Z - 8);
        drawMesh(m, offsetX, offsetY, offsetZ);
    }
}
