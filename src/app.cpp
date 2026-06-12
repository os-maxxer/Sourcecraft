#include "app.h"
#include "ui.h"
#include "renderer.h"
#include "world_io.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <cmath>
#include <chrono>
#include <string>

static int chunkCoord(float coordinate) {
    return (int)std::floor(coordinate / Chunk::SIZE_X);
}

void runLoop(App &app) {
    SDL_Event ev;
    Uint32 lastTicks = SDL_GetTicks();
    while (app.running) {
        Uint32 now = SDL_GetTicks();
        float dt = (now - lastTicks) / 1000.0f;
        lastTicks = now;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) { app.running = false; app.state = AppState::QUIT; }
            else if (ev.type == SDL_KEYDOWN) {
                switch (app.state) {
                    case AppState::MAIN_MENU:
                        if (ev.key.keysym.sym == SDLK_DOWN) {
                            app.menuIndex = (app.menuIndex + 1) % app.mainMenu.size();
                        } else if (ev.key.keysym.sym == SDLK_UP) {
                            app.menuIndex = (app.menuIndex - 1 + app.mainMenu.size()) % app.mainMenu.size();
                        } else if (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_KP_ENTER) {
                            if (app.menuIndex == 0) {
                                app.world.clearChunks();
                                app.world.setSeed((uint64_t)SDL_GetTicks() ^ (uint64_t)std::chrono::high_resolution_clock::now().time_since_epoch().count());
                                app.world.ensureChunks(0, 0, 2);
                                app.player = Player();
                                app.state = AppState::LOADING;
                                SDL_Delay(100);
                                app.state = AppState::PLAY;
                                SDL_SetRelativeMouseMode(SDL_TRUE);
                            } else if (app.menuIndex == 1) {
                                app.world.clearChunks();
                                if (!loadWorld(app.world, "world.sav")) {
                                    app.world.setSeed((uint64_t)SDL_GetTicks() ^ (uint64_t)std::chrono::high_resolution_clock::now().time_since_epoch().count());
                                    app.world.ensureChunks(0, 0, 2);
                                }
                                app.player = Player();
                                app.state = AppState::LOADING;
                                SDL_Delay(100);
                                app.state = AppState::PLAY;
                                SDL_SetRelativeMouseMode(SDL_TRUE);
                            } else if (app.menuIndex == 2) {
                                app.running = false;
                                app.state = AppState::QUIT;
                            }
                        }
                        break;
                    case AppState::PLAY:
                        if (ev.key.keysym.sym == SDLK_ESCAPE) {
                            saveWorld(app.world, "world.sav");
                            SDL_SetRelativeMouseMode(SDL_FALSE);
                            app.state = AppState::MAIN_MENU;
                        }
                        break;
                    default:
                        if (ev.key.keysym.sym == SDLK_ESCAPE) app.state = AppState::MAIN_MENU;
                        break;
                }
            }
            else if (ev.type == SDL_WINDOWEVENT) {
                if (ev.window.event == SDL_WINDOWEVENT_SIZE_CHANGED) {
                    app.width = ev.window.data1;
                    app.height = ev.window.data2;
                    setupGL(app.width, app.height);
                }
            }
        }

        if (app.state == AppState::PLAY) {
            int mx, my;
            SDL_GetRelativeMouseState(&mx, &my);
            app.player.yaw += mx * 0.12f;
            app.player.pitch -= my * 0.12f;
            if (app.player.pitch > 89.0f) app.player.pitch = 89.0f;
            if (app.player.pitch < -89.0f) app.player.pitch = -89.0f;

            const Uint8* keystates = SDL_GetKeyboardState(NULL);
            float forward = 0, right = 0;
            if (keystates[SDL_SCANCODE_W]) forward += 1.0f;
            if (keystates[SDL_SCANCODE_S]) forward -= 1.0f;
            if (keystates[SDL_SCANCODE_D]) right += 1.0f;
            if (keystates[SDL_SCANCODE_A]) right -= 1.0f;

            float rad = app.player.yaw * 3.14159265f / 180.0f;
            float cx = cosf(rad), sx = sinf(rad);
            float vx = (forward * cx + right * sx) * app.player.speed * dt;
            float vz = (forward * -sx + right * cx) * app.player.speed * dt;
            app.player.x += vx;
            app.player.z += vz;

            int centerCx = chunkCoord(app.player.x);
            int centerCz = chunkCoord(app.player.z);
            app.world.ensureChunks(centerCx, centerCz, 2);
            app.world.unloadFarChunks(centerCx, centerCz, 3);
        }

        switch (app.state) {
            case AppState::MAIN_MENU: drawMainMenu(app); break;
            case AppState::CREATE_WORLD: drawCreateWorld(app); break;
            case AppState::SELECT_WORLD: drawSelectWorld(app); break;
            case AppState::LOADING: drawLoading(app); break;
            case AppState::PLAY: drawPlay(app); break;
            default:
                glClearColor(0,0,0,1);
                glClear(GL_COLOR_BUFFER_BIT);
                break;
        }

        SDL_GL_SwapWindow(app.window);
        SDL_Delay(16);
    }
}
