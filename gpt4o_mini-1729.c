//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WIDTH 640
#define HEIGHT 480
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 60
#define BALL_SIZE 10
#define PADDLE_SPEED 7
#define BALL_SPEED 4

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

void movePaddle(Paddle *paddle, int dy) {
    paddle->y += dy;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > HEIGHT - paddle->height) paddle->y = HEIGHT - paddle->height;
}

void moveBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off top and bottom
    if (ball->y <= 0 || ball->y >= HEIGHT - BALL_SIZE) {
        ball->dy = -ball->dy;
    }
}

bool checkCollision(Paddle *paddle, Ball *ball) {
    return (ball->x < paddle->x + paddle->width &&
            ball->x + BALL_SIZE > paddle->x &&
            ball->y < paddle->y + paddle->height &&
            ball->y + BALL_SIZE > paddle->y);
}

void resetBall(Ball *ball) {
    ball->x = WIDTH / 2 - BALL_SIZE / 2;
    ball->y = HEIGHT / 2 - BALL_SIZE / 2;
    ball->dx = (ball->dx < 0) ? BALL_SPEED : -BALL_SPEED; 
    ball->dy = (rand() % 2 == 0) ? BALL_SPEED : -BALL_SPEED; 
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Pong Game with AI",
                                           SDL_WINDOWPOS_UNDEFINED,
                                           SDL_WINDOWPOS_UNDEFINED,
                                           WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle player = {30, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle ai = {WIDTH - 30 - PADDLE_WIDTH, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {WIDTH / 2 - BALL_SIZE / 2, HEIGHT / 2 - BALL_SIZE / 2, BALL_SPEED, BALL_SPEED};

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP]) {
            movePaddle(&player, -PADDLE_SPEED);
        }
        if (state[SDL_SCANCODE_DOWN]) {
            movePaddle(&player, PADDLE_SPEED);
        }

        moveBall(&ball);

        // AI Movement
        if (ai.y + PADDLE_HEIGHT / 2 < ball.y) {
            movePaddle(&ai, PADDLE_SPEED);
        } else if (ai.y + PADDLE_HEIGHT / 2 > ball.y) {
            movePaddle(&ai, -PADDLE_SPEED);
        }

        // Check for ball collision with paddles
        if (checkCollision(&player, &ball) || checkCollision(&ai, &ball)) {
            ball.dx = -ball.dx; // Reverse ball direction on paddle hit
        }

        // Reset ball if it goes out of bounds
        if (ball.x < 0 || ball.x > WIDTH) {
            resetBall(&ball);
        }

        // Clear and redraw
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect playerRect = {player.x, player.y, player.width, player.height};
        SDL_Rect aiRect = {ai.x, ai.y, ai.width, ai.height};
        SDL_Rect ballRect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};

        SDL_RenderFillRect(renderer, &playerRect);
        SDL_RenderFillRect(renderer, &aiRect);
        SDL_RenderFillRect(renderer, &ballRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly ~60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}