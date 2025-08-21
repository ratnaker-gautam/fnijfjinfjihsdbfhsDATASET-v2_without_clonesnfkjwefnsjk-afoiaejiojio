//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: excited
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define ROWS 5
#define COLS 10

typedef struct {
    float x, y;
    float dx, dy;
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    bool active;
    float x, y;
} Brick;

void initBall(Ball *ball) {
    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT - 50;
    ball->dx = 5.0f;
    ball->dy = -5.0f;
}

void initPaddle(Paddle *paddle) {
    paddle->x = (WINDOW_WIDTH - PADDLE_WIDTH) / 2;
    paddle->y = WINDOW_HEIGHT - 40;
}

void initBricks(Brick bricks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            bricks[i][j].active = true;
            bricks[i][j].x = j * (BRICK_WIDTH + 10) + 35;
            bricks[i][j].y = i * (BRICK_HEIGHT + 10) + 50;
        }
    }
}

void drawBall(SDL_Renderer *renderer, Ball *ball) {
    SDL_Rect rect = { (int)ball->x, (int)ball->y, BALL_SIZE, BALL_SIZE };
    SDL_RenderFillRect(renderer, &rect);
}

void drawPaddle(SDL_Renderer *renderer, Paddle *paddle) {
    SDL_Rect rect = { (int)paddle->x, (int)paddle->y, PADDLE_WIDTH, PADDLE_HEIGHT };
    SDL_RenderFillRect(renderer, &rect);
}

void drawBricks(SDL_Renderer *renderer, Brick bricks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (bricks[i][j].active) {
                SDL_Rect rect = { (int)bricks[i][j].x, (int)bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void handleCollision(Ball *ball, Paddle *paddle, Brick bricks[ROWS][COLS]) {
    // Ball and paddle collision
    if (ball->x + BALL_SIZE > paddle->x && ball->x < paddle->x + PADDLE_WIDTH &&
        ball->y + BALL_SIZE > paddle->y) {
        ball->dy = -ball->dy;
        ball->y = paddle->y - BALL_SIZE; // Place above paddle
    }

    // Ball and bricks collision
    for (int i = 0; i < ROWS; ++i) {
        for (int j = 0; j < COLS; ++j) {
            if (bricks[i][j].active) {
                if (ball->x + BALL_SIZE > bricks[i][j].x &&
                    ball->x < bricks[i][j].x + BRICK_WIDTH &&
                    ball->y + BALL_SIZE > bricks[i][j].y &&
                    ball->y < bricks[i][j].y + BRICK_HEIGHT) {
                    bricks[i][j].active = false;  // Disable the brick
                    ball->dy = -ball->dy; // Bounce off
                }
            }
        }
    }
}

void updateBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Ball collision with walls
    if (ball->x < 0 || ball->x + BALL_SIZE > WINDOW_WIDTH) {
        ball->dx = -ball->dx; // Bounce off side walls
    }
    if (ball->y < 0) {
        ball->dy = -ball->dy; // Bounce off top wall
    }
    if (ball->y > WINDOW_HEIGHT) {
        // Ball lost
        ball->y = WINDOW_HEIGHT - 50; // Reset above paddle
        ball->dx = 5.0f; // Reset speed
        ball->dy = -5.0f;
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Ball ball;
    Paddle paddle;
    Brick bricks[ROWS][COLS];
    initBall(&ball);
    initPaddle(&paddle);
    initBricks(bricks);

    bool running = true;
    SDL_Event event;
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 10;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) {
            paddle.x += 10;
        }

        updateBall(&ball);
        handleCollision(&ball, &paddle, bricks);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        drawBall(renderer, &ball);
        drawPaddle(renderer, &paddle);
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        drawBricks(renderer, bricks);

        SDL_RenderPresent(renderer);

        SDL_Delay(16); // About 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}