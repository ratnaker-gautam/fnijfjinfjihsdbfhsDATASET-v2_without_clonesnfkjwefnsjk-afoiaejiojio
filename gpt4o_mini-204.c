//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: calm
#include <SDL2/SDL.h>
#include <stdlib.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 20
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30

typedef struct {
    int x, y, w, h;
} Rect;

typedef struct {
    Rect paddle;
    Rect ball;
    int ballVelocityX, ballVelocityY;
    bool bricks[10][12]; // 10 rows and 12 columns of bricks
} GameState;

void initGame(GameState *state) {
    state->paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2;
    state->paddle.y = SCREEN_HEIGHT - PADDLE_HEIGHT - 10;
    state->paddle.w = PADDLE_WIDTH;
    state->paddle.h = PADDLE_HEIGHT;

    state->ball.x = (SCREEN_WIDTH - BALL_SIZE) / 2;
    state->ball.y = state->paddle.y - BALL_SIZE;
    state->ball.w = BALL_SIZE;
    state->ball.h = BALL_SIZE;

    state->ballVelocityX = 5;
    state->ballVelocityY = -5;

    for (int i = 0; i < 10; i++)
        for (int j = 0; j < 12; j++)
            state->bricks[i][j] = true;
}

void handleInput(GameState *state, bool *running, SDL_Event *event) {
    while (SDL_PollEvent(event)) {
        if (event->type == SDL_QUIT) {
            *running = false;
        }
        if (event->type == SDL_KEYDOWN) {
            if (event->key.keysym.sym == SDLK_ESCAPE) {
                *running = false;
            }
        }
    }

    const Uint8 *stateKeys = SDL_GetKeyboardState(NULL);
    if (stateKeys[SDL_SCANCODE_LEFT] && state->paddle.x > 0) {
        state->paddle.x -= 10;
    }
    if (stateKeys[SDL_SCANCODE_RIGHT] && state->paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
        state->paddle.x += 10;
    }
}

void updateGame(GameState *state) {
    state->ball.x += state->ballVelocityX;
    state->ball.y += state->ballVelocityY;

    if (state->ball.x <= 0 || state->ball.x >= SCREEN_WIDTH - BALL_SIZE) {
        state->ballVelocityX = -state->ballVelocityX;
    }
    if (state->ball.y <= 0) {
        state->ballVelocityY = -state->ballVelocityY;
    }
    if (state->ball.y >= SCREEN_HEIGHT) {
        // Reset the ball if it goes out of bounds
        state->ball.x = (SCREEN_WIDTH - BALL_SIZE) / 2;
        state->ball.y = state->paddle.y - BALL_SIZE;
        state->ballVelocityY = -state->ballVelocityY;
    }

    // Paddle collision
    if (SDL_HasIntersection(&(SDL_Rect){state->paddle.x, state->paddle.y, state->paddle.w, state->paddle.h},
                            &(SDL_Rect){state->ball.x, state->ball.y, state->ball.w, state->ball.h})) {
        state->ballVelocityY = -state->ballVelocityY;
        state->ball.y = state->paddle.y - BALL_SIZE; // Position the ball above the paddle
    }

    // Brick collision
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 12; j++) {
            if (state->bricks[i][j]) {
                Rect brick = {j * BRICK_WIDTH + 10, i * BRICK_HEIGHT + 10, BRICK_WIDTH, BRICK_HEIGHT};
                if (SDL_HasIntersection(&(SDL_Rect){state->ball.x, state->ball.y, state->ball.w, state->ball.h}, 
                                          &(SDL_Rect){brick.x, brick.y, brick.w, brick.h})) {
                    state->bricks[i][j] = false; // Remove the brick
                    state->ballVelocityY = -state->ballVelocityY; // Bounce the ball
                }
            }
        }
    }
}

void drawGame(SDL_Renderer *renderer, GameState *state) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect paddleRect = {state->paddle.x, state->paddle.y, state->paddle.w, state->paddle.h};
    SDL_RenderFillRect(renderer, &paddleRect);

    SDL_Rect ballRect = {state->ball.x, state->ball.y, state->ball.w, state->ball.h};
    SDL_RenderFillRect(renderer, &ballRect);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 12; j++) {
            if (state->bricks[i][j]) {
                SDL_Rect brickRect = {j * BRICK_WIDTH + 10, i * BRICK_HEIGHT + 10, BRICK_WIDTH, BRICK_HEIGHT};
                SDL_RenderFillRect(renderer, &brickRect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    GameState state;
    SDL_Event event;
    bool running = true;

    initGame(&state);

    while (running) {
        handleInput(&state, &running, &event);
        updateGame(&state);
        drawGame(renderer, &state);
        SDL_Delay(16); // Frame delay for ~60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}