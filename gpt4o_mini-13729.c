//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: expert-level
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 25
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    SDL_Rect rect;
    bool isAlive;
} Brick;

typedef struct {
    SDL_Rect paddle;
    int speed;
} Paddle;

typedef struct {
    SDL_Rect ball;
    int speedX, speedY;
} Ball;

void initializeBricks(Brick bricks[BRICK_ROWS][BRICK_COLS]) {
    for (int r = 0; r < BRICK_ROWS; r++) {
        for (int c = 0; c < BRICK_COLS; c++) {
            bricks[r][c].rect.x = c * (BRICK_WIDTH + 10) + 35;
            bricks[r][c].rect.y = r * (BRICK_HEIGHT + 10) + 50;
            bricks[r][c].rect.w = BRICK_WIDTH;
            bricks[r][c].rect.h = BRICK_HEIGHT;
            bricks[r][c].isAlive = true;
        }
    }
}

void resetBall(Ball *ball) {
    ball->ball.x = SCREEN_WIDTH / 2 - BALL_SIZE / 2;
    ball->ball.y = SCREEN_HEIGHT - 100;
    ball->speedX = 5;
    ball->speedY = -5;
}

bool checkCollision(SDL_Rect rectA, SDL_Rect rectB) {
    return SDL_HasIntersection(&rectA, &rectB);
}

void gameLoop() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone",
                                           SDL_WINDOWPOS_CENTERED,
                                           SDL_WINDOWPOS_CENTERED,
                                           SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle paddle = { {SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2, SCREEN_HEIGHT - PADDLE_HEIGHT - 10, PADDLE_WIDTH, PADDLE_HEIGHT}, 10 };
    Ball ball;
    resetBall(&ball);

    Brick bricks[BRICK_ROWS][BRICK_COLS];
    initializeBricks(bricks);
    
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.paddle.x > 0) {
            paddle.paddle.x -= paddle.speed;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.paddle.x += paddle.speed;
        }

        ball.ball.x += ball.speedX;
        ball.ball.y += ball.speedY;

        // Ball-wall collision
        if (ball.ball.x <= 0 || ball.ball.x >= SCREEN_WIDTH - BALL_SIZE) {
            ball.speedX = -ball.speedX;
        }
        if (ball.ball.y <= 0) {
            ball.speedY = -ball.speedY;
        }

        // Ball-paddle collision
        if (checkCollision(ball.ball, paddle.paddle)) {
            ball.speedY = -ball.speedY;
        }

        // Ball-brick collision
        for (int r = 0; r < BRICK_ROWS; r++) {
            for (int c = 0; c < BRICK_COLS; c++) {
                if (bricks[r][c].isAlive && checkCollision(ball.ball, bricks[r][c].rect)) {
                    ball.speedY = -ball.speedY;
                    bricks[r][c].isAlive = false;
                }
            }
        }

        // Check if ball fell below the paddle
        if (ball.ball.y > SCREEN_HEIGHT) {
            resetBall(&ball);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        // Draw paddle
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &paddle.paddle);

        // Draw ball
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        SDL_RenderFillRect(renderer, &ball.ball);

        // Draw bricks
        for (int r = 0; r < BRICK_ROWS; r++) {
            for (int c = 0; c < BRICK_COLS; c++) {
                if (bricks[r][c].isAlive) {
                    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
                    SDL_RenderFillRect(renderer, &bricks[r][c].rect);
                }
            }
        }

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main() {
    gameLoop();
    return 0;
}