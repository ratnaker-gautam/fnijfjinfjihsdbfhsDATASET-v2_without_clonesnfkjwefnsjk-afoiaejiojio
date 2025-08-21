//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: detailed
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 20
#define ROWS 5
#define COLS 10

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int xVel, yVel;
} Ball;

typedef struct {
    SDL_Rect rect;
    bool isActive;
} Brick;

void initBricks(Brick bricks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            bricks[i][j].rect.x = j * (BRICK_WIDTH + 5) + 30;
            bricks[i][j].rect.y = i * (BRICK_HEIGHT + 5) + 30;
            bricks[i][j].rect.w = BRICK_WIDTH;
            bricks[i][j].rect.h = BRICK_HEIGHT;
            bricks[i][j].isActive = true;
        }
    }
}

void renderBricks(SDL_Renderer *renderer, Brick bricks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (bricks[i][j].isActive) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_RenderFillRect(renderer, &bricks[i][j].rect);
            }
        }
    }
}

void checkCollision(Paddle *paddle, Ball *ball, Brick bricks[ROWS][COLS]) {
    // Paddle collision
    if (ball->x >= paddle->x && ball->x <= paddle->x + paddle->width &&
        ball->y + BALL_SIZE >= paddle->y) {
        ball->yVel = -ball->yVel;
    }

    // Brick collision
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (bricks[i][j].isActive) {
                if (SDL_HasIntersection(&bricks[i][j].rect, &(SDL_Rect){ball->x, ball->y, BALL_SIZE, BALL_SIZE})) {
                    ball->yVel = -ball->yVel;
                    bricks[i][j].isActive = false; // Remove brick
                }
            }
        }
    }
}

void handleInput(Paddle *paddle, const Uint8 *keystate) {
    if (keystate[SDL_SCANCODE_LEFT] && paddle->x > 0) {
        paddle->x -= 10;
    }
    if (keystate[SDL_SCANCODE_RIGHT] && paddle->x < WINDOW_WIDTH - PADDLE_WIDTH) {
        paddle->x += 10;
    }
}

void updateBall(Ball *ball) {
    ball->x += ball->xVel;
    ball->y += ball->yVel;

    // Ball collision with walls
    if (ball->x <= 0 || ball->x >= WINDOW_WIDTH - BALL_SIZE) {
        ball->xVel = -ball->xVel;
    }
    if (ball->y <= 0) {
        ball->yVel = -ball->yVel;
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        fprintf(stderr, "Could not create window: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    Paddle paddle = {WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2, WINDOW_HEIGHT - PADDLE_HEIGHT - 10, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 5, -5};
    Brick bricks[ROWS][COLS];
    initBricks(bricks);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *keystate = SDL_GetKeyboardState(NULL);
        handleInput(&paddle, keystate);
        updateBall(&ball);
        checkCollision(&paddle, &ball, bricks);

        if (ball.y >= WINDOW_HEIGHT) {
            printf("Game Over! Ball fell!\n");
            running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        renderBricks(renderer, bricks);
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &(SDL_Rect){paddle.x, paddle.y, paddle.width, paddle.height});
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_RenderFillRect(renderer, &(SDL_Rect){ball.x, ball.y, BALL_SIZE, BALL_SIZE});
        SDL_RenderPresent(renderer);

        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}