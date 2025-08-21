//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: complete
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 20
#define ROWS 5
#define COLS 10

typedef struct {
    float x, y;
    float dx, dy;
} Ball;

typedef struct {
    float x, y;
    bool isActive;
} Brick;

typedef struct {
    float x, y;
} Paddle;

void initBricks(Brick bricks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 5);
            bricks[i][j].y = i * (BRICK_HEIGHT + 5);
            bricks[i][j].isActive = true;
        }
    }
}

void resetBall(Ball *ball) {
    ball->x = SCREEN_WIDTH / 2;
    ball->y = SCREEN_HEIGHT / 2;
    ball->dx = 5.0f * ((rand() % 2 == 0) ? 1 : -1);
    ball->dy = -5.0f;
}

void handleCollision(Ball *ball, Paddle *paddle, Brick bricks[ROWS][COLS]) {
    // Check collision with paddle
    if (ball->x + BALL_SIZE > paddle->x && ball->x < paddle->x + PADDLE_WIDTH &&
        ball->y + BALL_SIZE > paddle->y && ball->y + BALL_SIZE < paddle->y + PADDLE_HEIGHT) {
        ball->dy = -ball->dy;
        ball->y = paddle->y - BALL_SIZE; // place ball above paddle
    }

    // Check collision with bricks
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (bricks[i][j].isActive) {
                if (ball->x + BALL_SIZE > bricks[i][j].x && 
                    ball->x < bricks[i][j].x + BRICK_WIDTH &&
                    ball->y + BALL_SIZE > bricks[i][j].y && 
                    ball->y < bricks[i][j].y + BRICK_HEIGHT) {
                    ball->dy = -ball->dy;
                    bricks[i][j].isActive = false; // deactivate brick
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Breakout Clone",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Paddle paddle = { SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2, SCREEN_HEIGHT - 50 };
    Ball ball;
    resetBall(&ball);
    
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

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 10;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x += 10;
        }

        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.x <= 0 || ball.x + BALL_SIZE >= SCREEN_WIDTH) {
            ball.dx = -ball.dx;
        }
        if (ball.y <= 0) {
            ball.dy = -ball.dy;
        }
        if (ball.y > SCREEN_HEIGHT) {
            printf("Game Over!\n");
            running = false; // Reset the game if the ball goes out
        }
        
        handleCollision(&ball, &paddle, bricks);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect paddleRect = { (int)paddle.x, (int)paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_RenderFillRect(renderer, &paddleRect);

        SDL_Rect ballRect = { (int)ball.x, (int)ball.y, BALL_SIZE, BALL_SIZE };
        SDL_RenderFillRect(renderer, &ballRect);

        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (bricks[i][j].isActive) {
                    SDL_Rect brickRect = { (int)bricks[i][j].x, (int)bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT };
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    SDL_RenderFillRect(renderer, &brickRect);
                }
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Delay to cap frame rate
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}