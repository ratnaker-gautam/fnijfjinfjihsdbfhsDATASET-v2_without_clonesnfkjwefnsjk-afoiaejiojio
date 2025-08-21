//GPT-4o-mini DATASET v1.0 Category: Fractal Generation ; Style: multiplayer
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define MAX_DEPTH 10

typedef struct {
    int id;
    int depth;
    SDL_Color color;
} Player;

void draw_branch(SDL_Renderer* renderer, float x, float y, float angle, float length, int depth) {
    if (depth == 0) return;
    
    float x_end = x + length * cos(angle);
    float y_end = y - length * sin(angle);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderDrawLine(renderer, (int)x, (int)y, (int)x_end, (int)y_end);
    
    draw_branch(renderer, x_end, y_end, angle - M_PI / 6, length * 0.7, depth - 1);
    draw_branch(renderer, x_end, y_end, angle + M_PI / 6, length * 0.7, depth - 1);
}

void render_frame(SDL_Renderer* renderer, Player players[], int num_players) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (int i = 0; i < num_players; i++) {
        draw_branch(renderer, WINDOW_WIDTH / 2, WINDOW_HEIGHT, -M_PI / 2, 100, players[i].depth);
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window* window = SDL_CreateWindow("Multiplayer Fractal Tree", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Could not create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    const int num_players = 2; // You can increase this for more players
    Player players[num_players];
    for (int i = 0; i < num_players; i++) {
        players[i].id = i;
        players[i].depth = 3; // Initial depth
        players[i].color = (SDL_Color){ 255, 0, 0, 255 }; // Player color
    }

    bool running = true;
    SDL_Event event;
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            else if (event.type == SDL_KEYDOWN) {
                for (int i = 0; i < num_players; i++) {
                    if (event.key.keysym.sym == SDLK_1 + i) { // Each player controls themselves
                        if (event.key.keysym.sym == SDLK_UP) {
                            if (players[i].depth < MAX_DEPTH) {
                                players[i].depth++;
                            }
                        } else if (event.key.keysym.sym == SDLK_DOWN) {
                            if (players[i].depth > 1) {
                                players[i].depth--;
                            }
                        }
                    }
                }
            }
        }
        
        render_frame(renderer, players, num_players);
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}