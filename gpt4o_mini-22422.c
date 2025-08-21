//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: grateful
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 20
#define BRICKS_PER_ROW 10
#define BRICK_ROWS 5

typedef struct {
    float x, y;
    float dx, dy;
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    bool isActive;
    float x, y;
} Brick;

void initializeBricks(Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            bricks[row][col].isActive = true;
            bricks[row][col].x = col * (BRICK_WIDTH + 5) + 50;
            bricks[row][col].y = row * (BRICK_HEIGHT + 5) + 30;
        }
    }
}

void drawPaddle(SDL_Renderer *renderer, Paddle paddle) {
    SDL_Rect rect = {paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBall(SDL_Renderer *renderer, Ball ball) {
    SDL_Rect rect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBricks(SDL_Renderer *renderer, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            if (bricks[row][col].isActive) {
                SDL_Rect rect = {bricks[row][col].x, bricks[row][col].y, BRICK_WIDTH, BRICK_HEIGHT};
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void handleCollision(Ball *ball, Paddle *paddle, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    // Ball and Paddle collision
    if (ball->y + BALL_SIZE >= paddle->y && ball->x + BALL_SIZE >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH) {
        ball->dy = -ball->dy; // Bounce the ball
    }

    // Ball and Bricks collision
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            if (bricks[row][col].isActive) {
                if (ball->x + BALL_SIZE >= bricks[row][col].x && ball->x <= bricks[row][col].x + BRICK_WIDTH &&
                    ball->y + BALL_SIZE >= bricks[row][col].y && ball->y <= bricks[row][col].y + BRICK_HEIGHT) {
                    bricks[row][col].isActive = false; // Remove brick
                    ball->dy = -ball->dy; // Bounce the ball
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Grateful Breakout Game Clone",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    Ball ball = {400, 300, 2.0, -2.0};
    Paddle paddle = {WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2, WINDOW_HEIGHT - PADDLE_HEIGHT - 10};
    Brick bricks[BRICK_ROWS][BRICKS_PER_ROW];
    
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
        if (state[SDL_SCANCODE_LEFT]) {
            paddle.x -= 5.0;
            if (paddle.x < 0) paddle.x = 0;
        }
        if (state[SDL_SCANCODE_RIGHT]) {
            paddle.x += 5.0;
            if (paddle.x > WINDOW_WIDTH - PADDLE_WIDTH) paddle.x = WINDOW_WIDTH - PADDLE_WIDTH;
        }

        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.x <= 0 || ball.x + BALL_SIZE >= WINDOW_WIDTH) ball.dx = -ball.dx;
        if (ball.y <= 0) ball.dy = -ball.dy;
        if (ball.y + BALL_SIZE >= WINDOW_HEIGHT) {
            printf("Game Over! Better luck next time!\n");
            running = false;
        }

        handleCollision(&ball, &paddle, bricks);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        drawBricks(renderer, bricks);
        drawPaddle(renderer, paddle);
        drawBall(renderer, ball);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}