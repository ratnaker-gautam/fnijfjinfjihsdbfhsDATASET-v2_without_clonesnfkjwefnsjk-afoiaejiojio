//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: post-apocalyptic
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define ROWS 5
#define COLUMNS 10

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

typedef struct {
    int x, y, w, h, destroyed;
} Brick;

Paddle paddle;
Ball ball;
Brick bricks[ROWS][COLUMNS];

void init() {
    paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = SCREEN_HEIGHT - 50;
    
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.dx = 4;
    ball.dy = -4;

    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            bricks[i][j].x = j * BRICK_WIDTH;
            bricks[i][j].y = i * BRICK_HEIGHT;
            bricks[i][j].w = BRICK_WIDTH;
            bricks[i][j].h = BRICK_HEIGHT;
            bricks[i][j].destroyed = 0;
        }
    }
}

void render(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 200, 200, 200, 255);
    SDL_Rect paddleRect = { paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
    SDL_RenderFillRect(renderer, &paddleRect);
    
    SDL_Rect ballRect = { ball.x, ball.y, BALL_SIZE, BALL_SIZE };
    SDL_RenderFillRect(renderer, &ballRect);
    
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (!bricks[i][j].destroyed) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_Rect brickRect = { bricks[i][j].x, bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT };
                SDL_RenderFillRect(renderer, &brickRect);
            }
        }
    }
}

void update() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= SCREEN_WIDTH - BALL_SIZE) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy;
    } else if (ball.y >= SCREEN_HEIGHT) {
        // Reset ball and paddle on falling
        ball.x = SCREEN_WIDTH / 2;
        ball.y = SCREEN_HEIGHT / 2;
    }

    // Ball collision with paddle
    if (ball.y + BALL_SIZE >= paddle.y && ball.x + BALL_SIZE >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        ball.dy = -ball.dy;
    }

    // Ball collision with bricks
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLUMNS; j++) {
            if (!bricks[i][j].destroyed) {
                if (ball.x < bricks[i][j].x + BRICK_WIDTH &&
                    ball.x + BALL_SIZE > bricks[i][j].x &&
                    ball.y < bricks[i][j].y + BRICK_HEIGHT &&
                    ball.y + BALL_SIZE > bricks[i][j].y) {
                    ball.dy = -ball.dy;
                    bricks[i][j].destroyed = 1;  // Mark brick as destroyed
                }
            }
        }
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        fprintf(stderr, "Could not initialize SDL: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Post-Apocalyptic Breakout",
                                            SDL_WINDOWPOS_UNDEFINED,
                                            SDL_WINDOWPOS_UNDEFINED,
                                            SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    init();

    SDL_Event event;
    int running = 1;
    const Uint8 *keystates = SDL_GetKeyboardState(NULL);

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        if (keystates[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 7;  // Move paddle left
        }
        if (keystates[SDL_SCANCODE_RIGHT] && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x += 7;  // Move paddle right
        }

        update();

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        render(renderer);
        SDL_RenderPresent(renderer);
        
        SDL_Delay(16);  // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}