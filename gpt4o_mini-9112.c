//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define BRICKS_ROW 10
#define BRICKS_COL 5

typedef struct {
    float x, y;
    float vx, vy;
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    float x, y;
    bool isActive;
} Brick;

void initBricks(Brick bricks[BRICKS_ROW][BRICKS_COL]) {
    for (int i = 0; i < BRICKS_ROW; i++) {
        for (int j = 0; j < BRICKS_COL; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 10) + 50; // Positioning with space between
            bricks[i][j].y = i * (BRICK_HEIGHT + 10) + 50;
            bricks[i][j].isActive = true;
        }
    }
}

void drawPaddle(SDL_Renderer *renderer, Paddle paddle) {
    SDL_Rect rect = { (int)paddle.x, (int)paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBall(SDL_Renderer *renderer, Ball ball) {
    SDL_Rect rect = { (int)(ball.x), (int)(ball.y), BALL_SIZE, BALL_SIZE };
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBricks(SDL_Renderer *renderer, Brick bricks[BRICKS_ROW][BRICKS_COL]) {
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int i = 0; i < BRICKS_ROW; i++) {
        for (int j = 0; j < BRICKS_COL; j++) {
            if (bricks[i][j].isActive) {
                SDL_Rect rect = { (int)bricks[i][j].x, (int)bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void checkCollision(Ball *ball, Paddle paddle) {
    if (ball->x + BALL_SIZE >= paddle.x && ball->x <= paddle.x + PADDLE_WIDTH &&
        ball->y + BALL_SIZE >= paddle.y && ball->y <= paddle.y + PADDLE_HEIGHT) {
        ball->vy = -ball->vy; // Bounce off the paddle
    }
}

void checkBrickCollision(Ball *ball, Brick bricks[BRICKS_ROW][BRICKS_COL]) {
    for (int i = 0; i < BRICKS_ROW; i++) {
        for (int j = 0; j < BRICKS_COL; j++) {
            if (bricks[i][j].isActive) {
                if (ball->x + BALL_SIZE >= bricks[i][j].x && ball->x <= bricks[i][j].x + BRICK_WIDTH &&
                    ball->y + BALL_SIZE >= bricks[i][j].y && ball->y <= bricks[i][j].y + BRICK_HEIGHT) {
                    ball->vy = -ball->vy; // Bounce off the brick
                    bricks[i][j].isActive = false; // "Break" the brick
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Game Clone", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle paddle = { (WINDOW_WIDTH - PADDLE_WIDTH) / 2, WINDOW_HEIGHT - PADDLE_HEIGHT - 20 };
    Ball ball = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 4, -4 };
    Brick bricks[BRICKS_ROW][BRICKS_COL];
    initBricks(bricks);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 10;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) {
            paddle.x += 10;
        }

        ball.x += ball.vx;
        ball.y += ball.vy;

        // Boundary collision
        if (ball.x <= 0 || ball.x >= WINDOW_WIDTH - BALL_SIZE) ball.vx = -ball.vx;
        if (ball.y <= 0) ball.vy = -ball.vy;

        checkCollision(&ball, paddle);
        checkBrickCollision(&ball, bricks);

        if (ball.y >= WINDOW_HEIGHT) {
            printf("Game Over! The ball fell below the paddle.\n");
            running = false;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        drawBricks(renderer, bricks);
        drawPaddle(renderer, paddle);
        drawBall(renderer, ball);
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Approx 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}