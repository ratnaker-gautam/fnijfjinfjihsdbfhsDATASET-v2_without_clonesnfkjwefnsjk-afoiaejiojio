//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: asynchronous
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 60
#define BALL_SIZE 10
#define PADDLE_SPEED 5
#define BALL_SPEED 3

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, dx, dy;
} Ball;

Paddle player;
Paddle ai;
Ball ball;

void resetGame() {
    player.x = 30;
    player.y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    ai.x = WINDOW_WIDTH - 30 - PADDLE_WIDTH;
    ai.y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    ball.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
    ball.dx = BALL_SPEED;
    ball.dy = BALL_SPEED;
}

void update(Paddle* paddle, Ball* ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Bounce off top and bottom walls
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->dy = -ball->dy;
    }

    // Bounce off paddles
    if ((ball->x <= paddle->x + paddle->width && ball->y + BALL_SIZE >= paddle->y && ball->y <= paddle->y + paddle->height) ||
        (ball->x + BALL_SIZE >= paddle->x && ball->y + BALL_SIZE >= paddle->y && ball->y <= paddle->y + paddle->height)) {
        ball->dx = -ball->dx;
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        resetGame();
    }
}

void moveAi() {
    if (ai.y + PADDLE_HEIGHT / 2 < ball.y) {
        ai.y += PADDLE_SPEED;
    } else if (ai.y + PADDLE_HEIGHT / 2 > ball.y) {
        ai.y -= PADDLE_SPEED;
    }

    // Keep AI paddle within window boundaries
    if (ai.y < 0) ai.y = 0;
    if (ai.y > WINDOW_HEIGHT - PADDLE_HEIGHT) ai.y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Pong Game",
                                          SDL_WINDOWPOS_UNDEFINED,
                                          SDL_WINDOWPOS_UNDEFINED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT,
                                          SDL_WINDOW_SHOWN);

    if (!window) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    resetGame();

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_UP && player.y > 0) {
                    player.y -= PADDLE_SPEED;
                }
                if (event.key.keysym.sym == SDLK_DOWN && player.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
                    player.y += PADDLE_SPEED;
                }
            }
        }

        moveAi();
        update(&player, &ball);
        update(&ai, &ball);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_Rect playerRect = { player.x, player.y, PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_Rect aiRect = { ai.x, ai.y, PADDLE_WIDTH, PADDLE_HEIGHT };
        SDL_Rect ballRect = { ball.x, ball.y, BALL_SIZE, BALL_SIZE };

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &playerRect);
        SDL_RenderFillRect(renderer, &aiRect);
        SDL_RenderFillRect(renderer, &ballRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}