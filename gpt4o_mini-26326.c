//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: standalone
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480
#define PADDLE_WIDTH 80
#define PADDLE_HEIGHT 15
#define BALL_SIZE 10
#define BLOCK_WIDTH 60
#define BLOCK_HEIGHT 20
#define ROWS 5
#define COLS 10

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
    bool exists;
} Block;

void initBlocks(Block blocks[ROWS][COLS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            blocks[i][j].x = j * BLOCK_WIDTH;
            blocks[i][j].y = i * BLOCK_HEIGHT;
            blocks[i][j].exists = true;
        }
    }
}

void drawBlocks(SDL_Renderer *renderer, Block blocks[ROWS][COLS]) {
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            if (blocks[i][j].exists) {
                SDL_Rect blockRect = {blocks[i][j].x, blocks[i][j].y, BLOCK_WIDTH, BLOCK_HEIGHT};
                SDL_RenderFillRect(renderer, &blockRect);
            }
        }
    }
}

void resetBall(Ball *ball) {
    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT - PADDLE_HEIGHT - BALL_SIZE;
    ball->dx = 5;
    ball->dy = -5;
}

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("Failed to initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("Failed to create window: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        printf("Failed to create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }

    Paddle paddle = {WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2, WINDOW_HEIGHT - PADDLE_HEIGHT - 10, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball;
    resetBall(&ball);
    Block blocks[ROWS][COLS];
    initBlocks(blocks);

    bool running = true;
    SDL_Event event;
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *keystates = SDL_GetKeyboardState(NULL);
        if (keystates[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 10;
        }
        if (keystates[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) {
            paddle.x += 10;
        }

        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.x < 0 || ball.x > WINDOW_WIDTH - BALL_SIZE) {
            ball.dx *= -1;
        }
        if (ball.y < 0) {
            ball.dy *= -1;
        }
        if (ball.y > WINDOW_HEIGHT) {
            resetBall(&ball); // Reset ball when it goes below the window
        }

        // Paddle collision
        if (ball.y + BALL_SIZE >= paddle.y && ball.x + BALL_SIZE >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
            ball.dy *= -1;
            ball.y = paddle.y - BALL_SIZE; // Ensure ball is positioned above the paddle
        }

        // Block collision
        for (int i = 0; i < ROWS; i++) {
            for (int j = 0; j < COLS; j++) {
                if (blocks[i][j].exists &&
                    ball.x + BALL_SIZE >= blocks[i][j].x &&
                    ball.x <= blocks[i][j].x + BLOCK_WIDTH &&
                    ball.y + BALL_SIZE >= blocks[i][j].y &&
                    ball.y <= blocks[i][j].y + BLOCK_HEIGHT) {
                    
                    blocks[i][j].exists = false;
                    ball.dy *= -1;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_Rect paddleRect = {paddle.x, paddle.y, paddle.width, paddle.height};
        SDL_RenderFillRect(renderer, &paddleRect);

        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_Rect ballRect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
        SDL_RenderFillRect(renderer, &ballRect);
        
        drawBlocks(renderer, blocks);
        
        SDL_RenderPresent(renderer);
        
        SDL_Delay(16); // Roughly 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}