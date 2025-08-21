//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: decentralized
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10

typedef struct {
    SDL_Rect rect;
    int speed;
} Paddle;

typedef struct {
    SDL_Rect rect;
    int speedX, speedY;
} Ball;

void movePaddle(Paddle *paddle, const Uint8 *state, int upKey, int downKey) {
    if (state[upKey] && paddle->rect.y > 0) {
        paddle->rect.y -= paddle->speed;
    }
    if (state[downKey] && paddle->rect.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
        paddle->rect.y += paddle->speed;
    }
}

void moveBall(Ball *ball) {
    ball->rect.x += ball->speedX;
    ball->rect.y += ball->speedY;

    if (ball->rect.y <= 0 || ball->rect.y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->speedY = -ball->speedY;
    }
}

bool checkCollision(SDL_Rect *a, SDL_Rect *b) {
    return SDL_HasIntersection(a, b);
}

void aiMovePaddle(Paddle *aiPaddle, Ball *ball) {
    if (ball->rect.y < aiPaddle->rect.y) {
        aiPaddle->rect.y -= aiPaddle->speed;
    } else if (ball->rect.y > aiPaddle->rect.y + PADDLE_HEIGHT) {
        aiPaddle->rect.y += aiPaddle->speed;
    }

    if (aiPaddle->rect.y < 0) aiPaddle->rect.y = 0;
    if (aiPaddle->rect.y > WINDOW_HEIGHT - PADDLE_HEIGHT) aiPaddle->rect.y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

void resetBall(Ball *ball) {
    ball->rect.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball->rect.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
    ball->speedX = (rand() % 2 == 0 ? 5 : -5);
    ball->speedY = (rand() % 2 == 0 ? 5 : -5);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle playerPaddle = {{50, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT}, 5};
    Paddle aiPaddle = {{WINDOW_WIDTH - 60, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT}, 3};
    Ball ball;
    
    resetBall(&ball);

    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        movePaddle(&playerPaddle, state, SDL_SCANCODE_W, SDL_SCANCODE_S);

        moveBall(&ball);
        aiMovePaddle(&aiPaddle, &ball);

        if (checkCollision(&playerPaddle.rect, &ball.rect) || checkCollision(&aiPaddle.rect, &ball.rect)) {
            ball.speedX = -ball.speedX;
        }

        if (ball.rect.x < 0 || ball.rect.x > WINDOW_WIDTH) {
            resetBall(&ball);
        }

        // Clear and draw
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &playerPaddle.rect);
        SDL_RenderFillRect(renderer, &aiPaddle.rect);
        SDL_RenderFillRect(renderer, &ball.rect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60fps
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}