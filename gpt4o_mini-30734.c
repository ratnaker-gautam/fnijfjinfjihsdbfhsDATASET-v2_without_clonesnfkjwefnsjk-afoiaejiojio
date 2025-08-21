//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: multiplayer
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define NUM_BRICKS_X (WINDOW_WIDTH / BRICK_WIDTH)
#define NUM_BRICKS_Y 5

typedef struct {
    int x, y;
    int w, h;
} Paddle;

typedef struct {
    int x, y;
    int dx, dy;
} Ball;

typedef struct {
    SDL_Rect rect;
    bool active;
} Brick;

void initBricks(Brick bricks[NUM_BRICKS_Y][NUM_BRICKS_X]) {
    for (int y = 0; y < NUM_BRICKS_Y; y++) {
        for (int x = 0; x < NUM_BRICKS_X; x++) {
            bricks[y][x].rect.x = x * BRICK_WIDTH;
            bricks[y][x].rect.y = y * BRICK_HEIGHT;
            bricks[y][x].rect.w = BRICK_WIDTH;
            bricks[y][x].rect.h = BRICK_HEIGHT;
            bricks[y][x].active = true;
        }
    }
}

void renderBricks(SDL_Renderer *renderer, Brick bricks[NUM_BRICKS_Y][NUM_BRICKS_X]) {
    for (int y = 0; y < NUM_BRICKS_Y; y++) {
        for (int x = 0; x < NUM_BRICKS_X; x++) {
            if (bricks[y][x].active) {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_RenderFillRect(renderer, &bricks[y][x].rect);
            }
        }
    }
}

void processInput(SDL_Event *event, Paddle *paddle1, Paddle *paddle2) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_W]) paddle1->y -= 5;
    if (state[SDL_SCANCODE_S]) paddle1->y += 5;
    if (state[SDL_SCANCODE_UP]) paddle2->y -= 5;
    if (state[SDL_SCANCODE_DOWN]) paddle2->y += 5;

    // Keep paddles within the screen bounds
    if (paddle1->y < 0) paddle1->y = 0;
    if (paddle1->y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle1->y = WINDOW_HEIGHT - PADDLE_HEIGHT;
    if (paddle2->y < 0) paddle2->y = 0;
    if (paddle2->y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle2->y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

void checkBallCollision(Ball *ball, Paddle *paddle1, Paddle *paddle2, Brick bricks[NUM_BRICKS_Y][NUM_BRICKS_X]) {
    // Paddle collision
    if (ball->x <= paddle1->x + paddle1->w && ball->y + BALL_SIZE >= paddle1->y && ball->y <= paddle1->y + paddle1->h) {
        ball->dx = -ball->dx;
    }
    if (ball->x + BALL_SIZE >= paddle2->x && ball->y + BALL_SIZE >= paddle2->y && ball->y <= paddle2->y + paddle2->h) {
        ball->dx = -ball->dx;
    }

    // Brick collision
    for (int y = 0; y < NUM_BRICKS_Y; y++) {
        for (int x = 0; x < NUM_BRICKS_X; x++) {
            if (bricks[y][x].active) {
                if (SDL_HasIntersection(&(SDL_Rect){ball->x, ball->y, BALL_SIZE, BALL_SIZE}, &bricks[y][x].rect)) {
                    bricks[y][x].active = false;
                    ball->dy = -ball->dy;
                }
            }
        }
    }
}

void updateBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Boundary collision
    if (ball->y <= 0 || ball->y + BALL_SIZE >= WINDOW_HEIGHT) {
        ball->dy = -ball->dy;
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Breakout Multiplayer", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle paddle1 = {20, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle paddle2 = {WINDOW_WIDTH - 30, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 4, 4};
    Brick bricks[NUM_BRICKS_Y][NUM_BRICKS_X];
    initBricks(bricks);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        processInput(&event, &paddle1, &paddle2);
        checkBallCollision(&ball, &paddle1, &paddle2, bricks);
        updateBall(&ball);

        // Clear screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw paddles
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, (SDL_Rect*)&paddle1);
        SDL_RenderFillRect(renderer, (SDL_Rect*)&paddle2);

        // Draw ball
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderFillRect(renderer, &(SDL_Rect){ball.x, ball.y, BALL_SIZE, BALL_SIZE});

        // Draw bricks
        renderBricks(renderer, bricks);

        // Present the renderer
        SDL_RenderPresent(renderer);
        
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}