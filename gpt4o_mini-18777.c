//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: portable
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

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

SDL_Window* window;
SDL_Renderer* renderer;
Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void init() {
    SDL_Init(SDL_INIT_VIDEO);
    window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    ball.x = SCREEN_WIDTH / 2;
    ball.y = SCREEN_HEIGHT / 2;
    ball.dx = 0.3f;
    ball.dy = -0.3f;

    paddle.x = (SCREEN_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = SCREEN_HEIGHT - PADDLE_HEIGHT - 10;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].isActive = true;
            bricks[i][j].x = j * (BRICK_WIDTH + 5) + 35;
            bricks[i][j].y = i * (BRICK_HEIGHT + 5) + 30;
        }
    }
}

void clean_up() {
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

void render() {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_Rect paddleRect = { paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &paddleRect);

    SDL_Rect ballRect = { ball.x, ball.y, BALL_SIZE, BALL_SIZE };
    SDL_RenderFillRect(renderer, &ballRect);

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].isActive) {
                SDL_Rect brickRect = { bricks[i][j].x, bricks[i][j].y, BRICK_WIDTH, BRICK_HEIGHT };
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_RenderFillRect(renderer, &brickRect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

void update() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Ball collision with walls
    if (ball.x <= 0 || ball.x >= SCREEN_WIDTH - BALL_SIZE) {
        ball.dx *= -1;
    }
    if (ball.y <= 0) {
        ball.dy *= -1;
    }

    // Ball collision with paddle
    if (ball.y + BALL_SIZE >= paddle.y && ball.x + BALL_SIZE >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH) {
        ball.dy *= -1;
        ball.y = paddle.y - BALL_SIZE;  // Place ball above the paddle
    }

    // Ball collision with bricks
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].isActive) {
                if (ball.x + BALL_SIZE >= bricks[i][j].x && ball.x <= bricks[i][j].x + BRICK_WIDTH &&
                    ball.y + BALL_SIZE >= bricks[i][j].y && ball.y <= bricks[i][j].y + BRICK_HEIGHT) {
                    bricks[i][j].isActive = false;
                    ball.dy *= -1; // Bounce off the brick
                }
            }
        }
    }
}

int main() {
    init();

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
            paddle.x -= 5;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x += 5;
        }

        update();
        render();
        SDL_Delay(16); // Cap the frame rate
    }

    clean_up();
    return 0;
}