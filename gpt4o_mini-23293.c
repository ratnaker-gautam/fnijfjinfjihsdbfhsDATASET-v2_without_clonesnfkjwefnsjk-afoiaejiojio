//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shocked
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    int x, y;
    bool destroyed;
} Brick;

Paddle paddle;
Ball ball;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void initBricks() {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 5) + 35;
            bricks[i][j].y = i * (BRICK_HEIGHT + 5) + 30;
            bricks[i][j].destroyed = false;
        }
    }
}

void resetGame() {
    paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = SCREEN_HEIGHT - PADDLE_HEIGHT - 10;
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.dx = 4;
    ball.dy = -4;
    initBricks();
}

bool checkCollision(int x1, int y1, int w1, int h1, int x2, int y2, int w2, int h2) {
    return x1 < x2 + w2 && x1 + w1 > x2 && y1 < y2 + h2 && y1 + h1 > y2;
}

void handleBall() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= SCREEN_WIDTH - BALL_SIZE) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy;
    }
    if (ball.y >= SCREEN_HEIGHT) {
        printf("Game Over! Restarting...\n");
        resetGame();
    }

    // Paddle collision
    if (checkCollision(ball.x, ball.y, BALL_SIZE, BALL_SIZE, paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT)) {
        ball.dy = -ball.dy;
        ball.y = paddle.y - BALL_SIZE; // Position the ball above the paddle
    }

    // Brick collision
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].destroyed) {
                if (checkCollision(ball.x, ball.y, BALL_SIZE, BALL_SIZE, bricks[i][j].x, bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT)) {
                    ball.dy = -ball.dy;
                    bricks[i][j].destroyed = true;
                }
            }
        }
    }
}

void draw(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
    
    // Draw paddle
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect paddleRect = {paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT};
    SDL_RenderFillRect(renderer, &paddleRect);

    // Draw ball
    SDL_Rect ballRect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
    SDL_RenderFillRect(renderer, &ballRect);

    // Draw bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (!bricks[i][j].destroyed) {
                SDL_Rect brickRect = {bricks[i][j].x, bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT};
                SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                SDL_RenderFillRect(renderer, &brickRect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Breakout Game Clone", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Window could not be created! SDL Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    // Initialize game elements
    paddle.width = PADDLE_WIDTH;
    paddle.height = PADDLE_HEIGHT;
    resetGame();

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_LEFT && paddle.x > 0) {
                    paddle.x -= 20; // Move left
                }
                if (event.key.keysym.sym == SDLK_RIGHT && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
                    paddle.x += 20; // Move right
                }
            }
        }

        handleBall();
        draw(renderer);
        SDL_Delay(16); // frame rate control
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}