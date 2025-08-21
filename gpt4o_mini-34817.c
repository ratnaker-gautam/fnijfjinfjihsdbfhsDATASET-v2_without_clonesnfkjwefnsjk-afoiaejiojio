//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multivariable
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 7
#define BALL_SPEED_X 5
#define BALL_SPEED_Y 5

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, size;
    int velX, velY;
} Ball;

void processInput(bool *running, Paddle *playerPaddle) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            *running = false;
        }
        if (event.type == SDL_KEYDOWN) {
            switch(event.key.keysym.sym) {
                case SDLK_ESCAPE:
                    *running = false;
                    break;
                case SDLK_UP:
                    playerPaddle->y -= PADDLE_SPEED;
                    break;
                case SDLK_DOWN:
                    playerPaddle->y += PADDLE_SPEED;
                    break;
            }
        }
    }
}

void updateAI(Paddle *aiPaddle, Ball *ball) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y -= PADDLE_SPEED;
    } else if (ball->y > aiPaddle->y + aiPaddle->height) {
        aiPaddle->y += PADDLE_SPEED;
    }
}

void updateBall(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    ball->x += ball->velX;
    ball->y += ball->velY;

    // Bounce off top and bottom
    if (ball->y <= 0 || ball->y + ball->size >= WINDOW_HEIGHT) {
        ball->velY = -ball->velY;
    }

    // Bounce off paddles
    if ((ball->x <= playerPaddle->x + playerPaddle->width && 
         ball->y + ball->size >= playerPaddle->y && 
         ball->y <= playerPaddle->y + playerPaddle->height) || 
        (ball->x + ball->size >= aiPaddle->x && 
         ball->y + ball->size >= aiPaddle->y && 
         ball->y <= aiPaddle->y + aiPaddle->height)) {
        ball->velX = -ball->velX;
    }
}

void render(SDL_Renderer *renderer, Paddle *playerPaddle, Paddle *aiPaddle, Ball *ball) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Draw paddles
    SDL_Rect playerRect = {playerPaddle->x, playerPaddle->y, playerPaddle->width, playerPaddle->height};
    SDL_Rect aiRect = {aiPaddle->x, aiPaddle->y, aiPaddle->width, aiPaddle->height};
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &playerRect);
    SDL_RenderFillRect(renderer, &aiRect);

    // Draw ball
    SDL_Rect ballRect = {ball->x, ball->y, ball->size, ball->size};
    SDL_RenderFillRect(renderer, &ballRect);

    SDL_RenderPresent(renderer);
}

int main() {
    SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER);

    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle playerPaddle = {20, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle aiPaddle = {WINDOW_WIDTH - 20 - PADDLE_WIDTH, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {WINDOW_WIDTH / 2 - BALL_SIZE / 2, WINDOW_HEIGHT / 2 - BALL_SIZE / 2, BALL_SIZE, BALL_SPEED_X, BALL_SPEED_Y};

    bool running = true;

    while (running) {
        processInput(&running, &playerPaddle);
        updateAI(&aiPaddle, &ball);
        updateBall(&ball, &playerPaddle, &aiPaddle);
        render(renderer, &playerPaddle, &aiPaddle, &ball);

        // Limit frame rate
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}