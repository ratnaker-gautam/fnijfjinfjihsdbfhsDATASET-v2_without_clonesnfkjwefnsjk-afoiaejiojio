//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: multiplayer
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

const int WIDTH = 800;
const int HEIGHT = 600;

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, w, h;
    int speedX, speedY;
} Ball;

void drawPaddle(SDL_Renderer *renderer, Paddle paddle) {
    SDL_Rect rect = { paddle.x, paddle.y, paddle.w, paddle.h };
    SDL_RenderFillRect(renderer, &rect);
}

void drawBall(SDL_Renderer *renderer, Ball ball) {
    SDL_Rect rect = { ball.x, ball.y, ball.w, ball.h };
    SDL_RenderFillRect(renderer, &rect);
}

void moveBall(Ball *ball) {
    ball->x += ball->speedX;
    ball->y += ball->speedY;
}

void handleCollisions(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    // Check collision with top and bottom
    if (ball->y <= 0 || ball->y + ball->h >= HEIGHT) {
        ball->speedY = -ball->speedY;
    }

    // Check collision with paddles
    if ((ball->x <= playerPaddle->x + playerPaddle->w && ball->y + ball->h >= playerPaddle->y && ball->y <= playerPaddle->y + playerPaddle->h) ||
        (ball->x + ball->w >= aiPaddle->x && ball->y + ball->h >= aiPaddle->y && ball->y <= aiPaddle->y + aiPaddle->h)) {
        ball->speedX = -ball->speedX;
    }
}

void aiMove(Ball *ball, Paddle *aiPaddle) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y -= 5; // Move up
    } else if (ball->y > aiPaddle->y + aiPaddle->h) {
        aiPaddle->y += 5; // Move down
    }

    // Prevent AI paddle from moving out of bounds
    if (aiPaddle->y < 0) aiPaddle->y = 0;
    if (aiPaddle->y > HEIGHT - aiPaddle->h) aiPaddle->y = HEIGHT - aiPaddle->h;
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle playerPaddle = { 20, HEIGHT / 2 - 50, 10, 100 };
    Paddle aiPaddle = { WIDTH - 30, HEIGHT / 2 - 50, 10, 100 };
    Ball ball = { WIDTH / 2 - 10, HEIGHT / 2 - 10, 20, 20, 5, 5 };

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W] && playerPaddle.y > 0) {
            playerPaddle.y -= 5; // Move up
        }
        if (state[SDL_SCANCODE_S] && playerPaddle.y + playerPaddle.h < HEIGHT) {
            playerPaddle.y += 5; // Move down
        }

        moveBall(&ball);
        handleCollisions(&ball, &playerPaddle, &aiPaddle);
        aiMove(&ball, &aiPaddle);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        drawPaddle(renderer, playerPaddle);
        drawPaddle(renderer, aiPaddle);
        drawBall(renderer, ball);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}