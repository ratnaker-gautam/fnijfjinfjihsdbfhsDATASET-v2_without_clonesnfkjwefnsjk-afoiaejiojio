//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: sophisticated
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 10
#define BALL_SPEED 6

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, dx, dy, size;
} Ball;

void render(SDL_Renderer *renderer, Paddle *player, Paddle *ai, Ball *ball) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Draw paddles
    SDL_Rect playerRect = { player->x, player->y, player->width, player->height };
    SDL_Rect aiRect = { ai->x, ai->y, ai->width, ai->height };
    SDL_Rect ballRect = { ball->x, ball->y, ball->size, ball->size };

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    SDL_RenderFillRect(renderer, &playerRect);
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderFillRect(renderer, &aiRect);
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
    SDL_RenderFillRect(renderer, &ballRect);

    SDL_RenderPresent(renderer);
}

void update_ai(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y -= PADDLE_SPEED;
    } else if (ball->y + ball->size > ai->y + ai->height) {
        ai->y += PADDLE_SPEED;
    }
    
    // Keep AI paddle within the window
    if (ai->y < 0) ai->y = 0;
    if (ai->y + ai->height > WINDOW_HEIGHT) ai->y = WINDOW_HEIGHT - ai->height;
}

void update_ball(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y + ball->size >= WINDOW_HEIGHT) {
        ball->dy = -ball->dy;
    }

    // Ball collision with paddles
    if ((ball->x <= player->x + player->width && ball->y < player->y + player->height && ball->y + ball->size > player->y) ||
        (ball->x + ball->size >= ai->x && ball->y < ai->y + ai->height && ball->y + ball->size > ai->y)) {
        ball->dx = -ball->dx;
    }

    // Ball reset if it goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->dx = (ball->dx < 0) ? -BALL_SPEED : BALL_SPEED; // Reset direction
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player = {50, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle ai = {WINDOW_WIDTH - 50 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, BALL_SPEED, BALL_SPEED, BALL_SIZE};

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W] && player.y > 0) {
            player.y -= PADDLE_SPEED;
        }
        if (state[SDL_SCANCODE_S] && player.y + PADDLE_HEIGHT < WINDOW_HEIGHT) {
            player.y += PADDLE_SPEED;
        }

        update_ai(&ai, &ball);
        update_ball(&ball, &player, &ai);
        render(renderer, &player, &ai, &ball);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}