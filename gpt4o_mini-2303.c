//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: energetic
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10
#define PADDLE_SPEED 7
#define BALL_SPEED_X 5
#define BALL_SPEED_Y 5

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, vx, vy;
} Ball;

void initializePaddle(Paddle* paddle, int x, int y) {
    paddle->x = x;
    paddle->y = y;
    paddle->w = PADDLE_WIDTH;
    paddle->h = PADDLE_HEIGHT;
}

void initializeBall(Ball* ball) {
    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT / 2;
    ball->vx = BALL_SPEED_X;
    ball->vy = BALL_SPEED_Y;
}

void drawPaddle(SDL_Renderer* renderer, Paddle* paddle) {
    SDL_Rect rect = { paddle->x, paddle->y, paddle->w, paddle->h };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void drawBall(SDL_Renderer* renderer, Ball* ball) {
    SDL_Rect rect = { ball->x, ball->y, BALL_SIZE, BALL_SIZE };
    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_RenderFillRect(renderer, &rect);
}

void updateBall(Ball* ball, Paddle* player, Paddle* ai) {
    ball->x += ball->vx;
    ball->y += ball->vy;
    
    // Bounce off the top and bottom walls
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->vy = -ball->vy;
    }

    // Bounce off paddles
    if ((ball->x <= player->x + player->w && ball->y + BALL_SIZE >= player->y && ball->y <= player->y + player->h) ||
        (ball->x + BALL_SIZE >= ai->x && ball->y + BALL_SIZE >= ai->y && ball->y <= ai->y + ai->h)) {
        ball->vx = -ball->vx;  // Reverse ball's x direction
    }

    // Reset ball if it goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->vx = BALL_SPEED_X * (ball->vx < 0 ? -1 : 1);  // Keep the same direction
    }
}

void updateAIPaddle(Paddle* ai, Ball* ball) {
    if (ai->y + ai->h / 2 < ball->y + BALL_SIZE / 2) {
        ai->y += PADDLE_SPEED;
    } else {
        ai->y -= PADDLE_SPEED;
    }

    // Keep AI paddle within screen limits
    if (ai->y < 0) ai->y = 0;
    if (ai->y > WINDOW_HEIGHT - ai->h) ai->y = WINDOW_HEIGHT - ai->h;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player, ai;
    Ball ball;
    initializePaddle(&player, 10, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2);
    initializePaddle(&ai, WINDOW_WIDTH - 10 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2);
    initializeBall(&ball);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP] && player.y > 0) {
            player.y -= PADDLE_SPEED;
        }
        if (state[SDL_SCANCODE_DOWN] && player.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
            player.y += PADDLE_SPEED;
        }

        updateBall(&ball, &player, &ai);
        updateAIPaddle(&ai, &ball);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        drawPaddle(renderer, &player);
        drawPaddle(renderer, &ai);
        drawBall(renderer, &ball);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}