//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600

typedef struct {
    float x, y;
    float dx, dy;
    int w, h;
} Paddle;

typedef struct {
    float x, y;
    float dx, dy;
    int r;
} Ball;

Paddle player1;
Paddle player2;
Ball ball;

bool running = true;

void init() {
    player1.x = 10;
    player1.y = SCREEN_HEIGHT / 2 - player1.h / 2;
    player1.w = 10;
    player1.h = 100;
    player2.x = SCREEN_WIDTH - 10 - player2.w;
    player2.y = SCREEN_HEIGHT / 2 - player2.h / 2;
    player2.w = 10;
    player2.h = 100;
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.r = 5;
    ball.dx = 100;
    ball.dy = 100;
}

void update() {
    // Update player1
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_W]) {
        player1.y -= 10;
    } else if (state[SDL_SCANCODE_S]) {
        player1.y += 10;
    }

    // Update player2 (AI)
    if (ball.y > player2.y + player2.h / 2) {
        player2.y += 10;
    } else if (ball.y < player2.y + player2.h / 2) {
        player2.y -= 10;
    }

    // Update ball
    ball.x += ball.dx * (1.0 / 60.0);
    ball.y += ball.dy * (1.0 / 60.0);

    // Check for collisions
    if (ball.x < 0 || ball.x > SCREEN_WIDTH) {
        ball.dx *= -1;
    }
    if (ball.y < 0 || ball.y > SCREEN_HEIGHT) {
        ball.dy *= -1;
    }
    if (ball.x < player1.x + player1.w && ball.y > player1.y && ball.y < player1.y + player1.h) {
        ball.dx *= -1;
    }
    if (ball.x > player2.x - player2.w && ball.y > player2.y && ball.y < player2.y + player2.h) {
        ball.dx *= -1;
    }
}

void draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect player1_rect = {player1.x, player1.y, player1.w, player1.h};
    SDL_RenderFillRect(renderer, &player1_rect);
    SDL_Rect player2_rect = {player2.x, player2.y, player2.w, player2.h};
    SDL_RenderFillRect(renderer, &player2_rect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect ball_rect = {ball.x - ball.r, ball.y - ball.r, ball.r * 2, ball.r * 2};
    SDL_RenderFillRect(renderer, &ball_rect);

    SDL_RenderPresent(renderer);
}

int main() {
    // Initialize SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Error initializing SDL: %s\n", SDL_GetError());
        return 1;
    }

    // Create a window
    SDL_Window *window = SDL_CreateWindow(
        "Pong",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        SCREEN_WIDTH,
        SCREEN_HEIGHT,
        0
    );
    if (window == NULL) {
        fprintf(stderr, "Error creating window: %s\n", SDL_GetError());
        return 1;
    }

    // Create a renderer
    SDL_Renderer *renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
    );
    if (renderer == NULL) {
        fprintf(stderr, "Error creating renderer: %s\n", SDL_GetError());
        return 1;
    }

    // Initialize the game
    init();

    // Game loop
    while (running) {
        // Handle events
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        // Update the game
        update();

        // Draw the game
        draw(renderer);
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}