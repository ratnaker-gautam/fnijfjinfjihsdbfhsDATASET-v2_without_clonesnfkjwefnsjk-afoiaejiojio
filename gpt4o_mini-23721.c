//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: irregular
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 20
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define BRICKS_PER_ROW 10
#define BRICKS_PER_COLUMN 5

SDL_Rect paddle, ball, bricks[BRICKS_PER_ROW * BRICKS_PER_COLUMN];
int brickCount;
bool running;

void init() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    paddle.x = (WINDOW_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = WINDOW_HEIGHT - PADDLE_HEIGHT - 10;
    paddle.w = PADDLE_WIDTH;
    paddle.h = PADDLE_HEIGHT;

    ball.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball.y = paddle.y - BALL_SIZE;
    ball.w = BALL_SIZE;
    ball.h = BALL_SIZE;

    // Initialize bricks
    brickCount = 0;
    for (int i = 0; i < BRICKS_PER_COLUMN; ++i) {
        for (int j = 0; j < BRICKS_PER_ROW; ++j) {
            bricks[brickCount].x = j * BRICK_WIDTH + (j + 1) * 5;
            bricks[brickCount].y = i * BRICK_HEIGHT + (i + 1) * 5;
            bricks[brickCount].w = BRICK_WIDTH;
            bricks[brickCount].h = BRICK_HEIGHT;
            brickCount++;
        }
    }

    running = true;

    // Game Loop
    int ballVelocityX = 5, ballVelocityY = -5;

    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) paddle.x -= 10;
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) paddle.x += 10;

        // Move the ball
        ball.x += ballVelocityX;
        ball.y += ballVelocityY;

        // Ball collision with walls
        if (ball.x <= 0 || ball.x >= WINDOW_WIDTH - BALL_SIZE) ballVelocityX = -ballVelocityX;
        if (ball.y <= 0) ballVelocityY = -ballVelocityY;

        // Ball collision with paddle
        if (SDL_HasIntersection(&ball, &paddle)) {
            ballVelocityY = -ballVelocityY;
            ball.y = paddle.y - BALL_SIZE; // place ball top on paddle
        }

        // Ball collision with bricks
        for (int i = 0; i < brickCount; ++i) {
            if (SDL_HasIntersection(&ball, &bricks[i])) {
                ballVelocityY = -ballVelocityY;

                // Remove brick by shifting the rest left
                for (int j = i; j < brickCount - 1; ++j) {
                    bricks[j] = bricks[j + 1];
                }
                brickCount--; // Decrease brick count
                break; // Exit the checking loop
            }
        }

        // Clear the screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw bricks
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        for (int i = 0; i < brickCount; i++) {
            SDL_RenderFillRect(renderer, &bricks[i]);
        }

        // Draw paddle
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &paddle);

        // Draw ball
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderFillRect(renderer, &ball);

        // Render everything
        SDL_RenderPresent(renderer);
        SDL_Delay(10); // control the speed of the game
    }

    // Cleanup
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char *argv[]) {
    init();
    return 0;
}