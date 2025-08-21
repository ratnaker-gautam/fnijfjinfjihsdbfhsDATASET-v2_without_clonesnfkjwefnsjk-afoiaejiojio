//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_ROWS 5
#define BRICK_COLUMNS 10
#define BRICK_WIDTH (WINDOW_WIDTH / BRICK_COLUMNS)
#define BRICK_HEIGHT 30

typedef struct {
    SDL_Rect rect;
    bool isActive;
} Brick;

typedef struct {
    SDL_Rect paddle;
    int speed;
} Paddle;

typedef struct {
    SDL_Rect ball;
    int xVel, yVel;
} Ball;

void initGame(Brick bricks[], Paddle *paddle, Ball *ball) {
    // Initialize bricks
    for (int i = 0; i < BRICK_ROWS * BRICK_COLUMNS; i++) {
        bricks[i].rect.x = (i % BRICK_COLUMNS) * BRICK_WIDTH;
        bricks[i].rect.y = (i / BRICK_COLUMNS) * BRICK_HEIGHT;
        bricks[i].rect.w = BRICK_WIDTH;
        bricks[i].rect.h = BRICK_HEIGHT;
        bricks[i].isActive = true;
    }

    // Initialize paddle
    paddle->paddle.x = (WINDOW_WIDTH - PADDLE_WIDTH) / 2;
    paddle->paddle.y = WINDOW_HEIGHT - PADDLE_HEIGHT - 10;
    paddle->paddle.w = PADDLE_WIDTH;
    paddle->paddle.h = PADDLE_HEIGHT;
    paddle->speed = 10;

    // Initialize ball
    ball->ball.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball->ball.y = WINDOW_HEIGHT / 2;
    ball->ball.w = BALL_SIZE;
    ball->ball.h = BALL_SIZE;
    ball->xVel = 4;
    ball->yVel = -4;
}

void handleInput(Paddle *paddle) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_LEFT] && paddle->paddle.x > 0) {
        paddle->paddle.x -= paddle->speed;
    }
    if (state[SDL_SCANCODE_RIGHT] && paddle->paddle.x < (WINDOW_WIDTH - PADDLE_WIDTH)) {
        paddle->paddle.x += paddle->speed;
    }
}

void updateBall(Ball *ball, Paddle paddle, Brick bricks[]) {
    ball->ball.x += ball->xVel;
    ball->ball.y += ball->yVel;

    // Bounce off walls
    if (ball->ball.x <= 0 || ball->ball.x >= WINDOW_WIDTH - BALL_SIZE) {
        ball->xVel = -ball->xVel;
    }
    if (ball->ball.y <= 0) {
        ball->yVel = -ball->yVel;
    }
    
    // Paddle collision
    if (SDL_HasIntersection(&ball->ball, &paddle.paddle)) {
        ball->yVel = -ball->yVel;
        ball->ball.y = paddle.paddle.y - BALL_SIZE; // Position ball above paddle
    }

    // Brick collision
    for (int i = 0; i < BRICK_ROWS * BRICK_COLUMNS; i++) {
        if (bricks[i].isActive && SDL_HasIntersection(&ball->ball, &bricks[i].rect)) {
            ball->yVel = -ball->yVel;
            bricks[i].isActive = false; // Remove brick
        }
    }

    // Check if ball hits bottom
    if (ball->ball.y >= WINDOW_HEIGHT) {
        ball->ball.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
        ball->ball.y = WINDOW_HEIGHT / 2;
        ball->xVel = 4;
        ball->yVel = -4; // Reset ball
    }
}

void render(SDL_Renderer *renderer, Paddle paddle, Ball ball, Brick bricks[]) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw bricks
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    for (int i = 0; i < BRICK_ROWS * BRICK_COLUMNS; i++) {
        if (bricks[i].isActive) {
            SDL_RenderFillRect(renderer, &bricks[i].rect);
        }
    }
    
    // Draw paddle
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(renderer, &paddle.paddle);
    
    // Draw ball
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer, &ball.ball);

    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_UNDEFINED, 
            SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Brick bricks[BRICK_ROWS * BRICK_COLUMNS];
    Paddle paddle;
    Ball ball;
    initGame(bricks, &paddle, &ball);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        handleInput(&paddle);
        updateBall(&ball, paddle, bricks);
        render(renderer, paddle, ball, bricks);
        SDL_Delay(16); // Cap the frame rate
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}