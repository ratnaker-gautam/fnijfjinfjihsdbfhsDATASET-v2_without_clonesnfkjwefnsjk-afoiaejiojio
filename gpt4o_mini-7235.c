//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: optimized
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 7
#define BALL_SPEED 5

typedef struct {
    int x, y;
    int w, h;
} Paddle;

typedef struct {
    int x, y;
    int vx, vy;
    int size;
} Ball;

void render(SDL_Renderer *renderer, Paddle *player, Paddle *ai, Ball *ball) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Clear to black
    SDL_RenderClear(renderer);

    SDL_Rect playerRect = { player->x, player->y, player->w, player->h };
    SDL_Rect aiRect = { ai->x, ai->y, ai->w, ai->h };
    SDL_Rect ballRect = { ball->x, ball->y, ball->size, ball->size };

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Set to white
    SDL_RenderFillRect(renderer, &playerRect);
    SDL_RenderFillRect(renderer, &aiRect);
    SDL_RenderFillRect(renderer, &ballRect);

    SDL_RenderPresent(renderer);
}

void updateBall(Ball *ball, Paddle *player, Paddle *ai) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    // Bounce when hitting top/bottom
    if (ball->y <= 0 || ball->y + ball->size >= WINDOW_HEIGHT) {
        ball->vy = -ball->vy;
    }

    // Bounce when hitting paddles
    if ((ball->x <= player->x + player->w && ball->y + ball->size >= player->y && ball->y <= player->y + player->h) ||
        (ball->x + ball->size >= ai->x && ball->y + ball->size >= ai->y && ball->y <= ai->y + ai->h)) {
        ball->vx = -ball->vx;
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->vx = (ball->vx < 0 ? -BALL_SPEED : BALL_SPEED);
    }
}

void updateAI(Ball *ball, Paddle *ai) {
    if (ball->y < ai->y) {
        ai->y -= PADDLE_SPEED;
    } else if (ball->y + ball->size > ai->y + ai->h) {
        ai->y += PADDLE_SPEED;
    }

    // Keep AI's paddle within window bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y + ai->h > WINDOW_HEIGHT) ai->y = WINDOW_HEIGHT - ai->h;
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player = { 50, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Paddle ai = { WINDOW_WIDTH - 50 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Ball ball = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, BALL_SPEED, BALL_SPEED, BALL_SIZE };

    bool running = true;
    SDL_Event event;
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false;
                }
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP] && player.y > 0) {
            player.y -= PADDLE_SPEED;
        }
        if (state[SDL_SCANCODE_DOWN] && player.y + player.h < WINDOW_HEIGHT) {
            player.y += PADDLE_SPEED;
        }

        updateBall(&ball, &player, &ai);
        updateAI(&ball, &ai);
        render(renderer, &player, &ai, &ball);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}