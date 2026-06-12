#pragma once
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <vector>
#include <string>
#include "world.h"
#include "player.h"

enum class AppState { MAIN_MENU, CREATE_WORLD, SELECT_WORLD, LOADING, PLAY, QUIT };

struct App {
    SDL_Window* window = nullptr;
    SDL_GLContext glContext = nullptr;
    int width = 1280;
    int height = 720;
    AppState state = AppState::MAIN_MENU;
    int menuIndex = 0;
    std::vector<std::string> mainMenu = {"Create World", "Load World", "Quit"};
    bool running = true;
    TTF_Font* font = nullptr;
    World world;
    Player player;
};

// main loop
void runLoop(App &app);
