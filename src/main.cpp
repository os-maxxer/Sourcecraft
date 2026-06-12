#include "app.h"
#include "renderer.h"
#include "ui.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <iostream>

int main(int argc, char** argv) {
    App app;
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS) != 0) {
        std::cerr << "SDL_Init failed: " << SDL_GetError() << std::endl;
        return 1;
    }

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MINOR_VERSION, 1);
    SDL_GL_SetAttribute(SDL_GL_DOUBLEBUFFER, 1);

    app.window = SDL_CreateWindow("Sourcecraft", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, app.width, app.height, SDL_WINDOW_OPENGL | SDL_WINDOW_RESIZABLE);
    if (!app.window) {
        std::cerr << "SDL_CreateWindow failed: " << SDL_GetError() << std::endl;
        SDL_Quit();
        return 2;
    }

    app.glContext = SDL_GL_CreateContext(app.window);
    if (!app.glContext) {
        std::cerr << "SDL_GL_CreateContext failed: " << SDL_GetError() << std::endl;
        SDL_DestroyWindow(app.window);
        SDL_Quit();
        return 3;
    }

    setupGL(app.width, app.height);

    if (TTF_Init() != 0) {
        std::cerr << "TTF_Init failed: " << TTF_GetError() << std::endl;
    } else {
        const char* fontPath = "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf";
        app.font = TTF_OpenFont(fontPath, 24);
        if (!app.font) std::cerr << "Failed to load font: " << TTF_GetError() << std::endl;
    }

    runLoop(app);

    SDL_GL_DeleteContext(app.glContext);
    SDL_DestroyWindow(app.window);
    if (app.font) TTF_CloseFont(app.font);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
