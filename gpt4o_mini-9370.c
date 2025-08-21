//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 600;
const int PADDLE_WIDTH = 10;
const int PADDLE_HEIGHT = 100;
const int BALL_SIZE = 10;

typedef struct Paddle {
    int x, y;
    int speed;
} Paddle;

typedef struct Ball {
    int x, y;
    int xVel, yVel;
} Ball;

void initPaddle(Paddle* paddle, int x, int y, int speed) {
    paddle->x = x;
    paddle->y = y;
    paddle->speed = speed;
}

void initBall(Ball* ball, int x, int y, int xVel, int yVel) {
    ball->x = x;
    ball->y = y;
    ball->xVel = xVel;
    ball->yVel = yVel;
}

void movePaddle(Paddle* paddle, bool up, bool down) {
    if (up && paddle->y > 0) {
        paddle->y -= paddle->speed;
    }
    if (down && paddle->y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
        paddle->y += paddle->speed;
    }
}

void moveBall(Ball* ball, Paddle* leftPaddle, Paddle* rightPaddle) {
    ball->x += ball->xVel;
    ball->y += ball->yVel;

    // Bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->yVel = -ball->yVel;
    }

    // Bounce off paddles
    if ((ball->x <= leftPaddle->x + PADDLE_WIDTH && 
         ball->y + BALL_SIZE >= leftPaddle->y && 
         ball->y <= leftPaddle->y + PADDLE_HEIGHT) || 
        (ball->x + BALL_SIZE >= rightPaddle->x && 
         ball->y + BALL_SIZE >= rightPaddle->y && 
         ball->y <= rightPaddle->y + PADDLE_HEIGHT)) {
        ball->xVel = -ball->xVel;
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->xVel = (ball->xVel < 0) ? -5 : 5;
        ball->yVel = 5;
    }
}

void moveAI(Paddle* aiPaddle, Ball* ball) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y -= aiPaddle->speed;
    }
    if (ball->y > aiPaddle->y + PADDLE_HEIGHT) {
        aiPaddle->y += aiPaddle->speed;
    }

    // Keep AI paddle within window boundaries
    if (aiPaddle->y < 0) {
        aiPaddle->y = 0;
    }
    if (aiPaddle->y > WINDOW_HEIGHT - PADDLE_HEIGHT) {
        aiPaddle->y = WINDOW_HEIGHT - PADDLE_HEIGHT;
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong Game",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH,
                                          WINDOW_HEIGHT,
                                          0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    Paddle leftPaddle, rightPaddle, aiPaddle;
    Ball ball;

    initPaddle(&leftPaddle, 50, (WINDOW_HEIGHT / 2) - (PADDLE_HEIGHT / 2), 5);
    initPaddle(&rightPaddle, WINDOW_WIDTH - 50 - PADDLE_WIDTH, (WINDOW_HEIGHT / 2) - (PADDLE_HEIGHT / 2), 5);
    initPaddle(&aiPaddle, WINDOW_WIDTH - 100, (WINDOW_HEIGHT / 2) - (PADDLE_HEIGHT / 2), 3);
    initBall(&ball, WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, 5, 5);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8* state = SDL_GetKeyboardState(NULL);
        movePaddle(&leftPaddle, state[SDL_SCANCODE_W], state[SDL_SCANCODE_S]);
        moveAI(&aiPaddle, &ball); // AI controls right paddle
        moveBall(&ball, &leftPaddle, &aiPaddle);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect leftRect = { leftPaddle.x, leftPaddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_Rect rightRect = { aiPaddle.x, aiPaddle.y, PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_Rect ballRect = { ball.x, ball.y, BALL_SIZE, BALL_SIZE };
        SDL_RenderFillRect(renderer, &leftRect);
        SDL_RenderFillRect(renderer, &rightRect);
        SDL_RenderFillRect(renderer, &ballRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}