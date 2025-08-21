//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: detailed
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define SCREEN_WIDTH 640
#define SCREEN_HEIGHT 480
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_WIDTH 60
#define BRICK_HEIGHT 20
#define BRICKS_PER_ROW 10
#define BRICK_ROWS 5

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, width, height;
    bool hit;
} Brick;

typedef struct {
    int x, y, dx, dy, size;
} Ball;

void initPaddle(Paddle *paddle) {
    paddle->width = PADDLE_WIDTH;
    paddle->height = PADDLE_HEIGHT;
    paddle->x = (SCREEN_WIDTH - paddle->width) / 2;
    paddle->y = SCREEN_HEIGHT - paddle->height - 10;
}

void initBall(Ball *ball) {
    ball->size = BALL_SIZE;
    ball->x = SCREEN_WIDTH / 2 - ball->size / 2;
    ball->y = SCREEN_HEIGHT / 2 - ball->size / 2;
    ball->dx = 3;
    ball->dy = -3;
}

void initBricks(Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_PER_ROW; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 5) + 35;
            bricks[i][j].y = i * (BRICK_HEIGHT + 5) + 30;
            bricks[i][j].width = BRICK_WIDTH;
            bricks[i][j].height = BRICK_HEIGHT;
            bricks[i][j].hit = false;
        }
    }
}

void drawPaddle(SDL_Renderer *renderer, Paddle *paddle) {
    SDL_Rect rect = {paddle->x, paddle->y, paddle->width, paddle->height};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBall(SDL_Renderer *renderer, Ball *ball) {
    SDL_Rect rect = {ball->x, ball->y, ball->size, ball->size};
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBricks(SDL_Renderer *renderer, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_PER_ROW; j++) {
            if (!bricks[i][j].hit) {
                SDL_Rect rect = {bricks[i][j].x, bricks[i][j].y, bricks[i][j].width, bricks[i][j].height};
                SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void handleCollision(Ball *ball, Paddle *paddle, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    // Paddle collision
    if (ball->x + ball->size > paddle->x && ball->x < paddle->x + paddle->width &&
        ball->y + ball->size > paddle->y) {
        ball->dy = -ball->dy; // Reflect ball upward
    }

    // Brick collision
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_PER_ROW; j++) {
            if (!bricks[i][j].hit) {
                if (ball->x + ball->size > bricks[i][j].x && ball->x < bricks[i][j].x + bricks[i][j].width &&
                    ball->y + ball->size > bricks[i][j].y && ball->y < bricks[i][j].y + bricks[i][j].height) {
                    ball->dy = -ball->dy; // Reflect ball
                    bricks[i][j].hit = true; // Mark brick as hit
                }
            }
        }
    }

    // Wall collision
    if (ball->x < 0 || ball->x + ball->size > SCREEN_WIDTH) {
        ball->dx = -ball->dx; // Reflect ball
    }
    if (ball->y < 0) {
        ball->dy = -ball->dy; // Reflect ball
    }
}

void updateBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle paddle;
    initPaddle(&paddle);

    Ball ball;
    initBall(&ball);

    Brick bricks[BRICK_ROWS][BRICKS_PER_ROW];
    initBricks(bricks);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *keys = SDL_GetKeyboardState(NULL);
        if (keys[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 5;
        }
        if (keys[SDL_SCANCODE_RIGHT] && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x += 5;
        }

        updateBall(&ball);
        handleCollision(&ball, &paddle, bricks);

        if (ball.y > SCREEN_HEIGHT) {
            printf("Game Over! Ball fell below the paddle.\n");
            running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        drawBricks(renderer, bricks);
        drawPaddle(renderer, &paddle);
        drawBall(renderer, &ball);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // approximately 60 fps
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}