//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: Donald Knuth
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, vx, vy;
} Ball;

void initialize(Paddle* player, Paddle* ai, Ball* ball) {
    player->x = 30;
    player->y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    player->w = PADDLE_WIDTH;
    player->h = PADDLE_HEIGHT;

    ai->x = WINDOW_WIDTH - 30 - PADDLE_WIDTH;
    ai->y = (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2;
    ai->w = PADDLE_WIDTH;
    ai->h = PADDLE_HEIGHT;

    ball->x = WINDOW_WIDTH / 2;
    ball->y = WINDOW_HEIGHT / 2;
    ball->vx = 5; // Initial horizontal velocity
    ball->vy = 5; // Initial vertical velocity
}

void update_ball(Ball* ball, Paddle* player, Paddle* ai) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->vy = -ball->vy;  // Bounce off top/bottom edges
    }

    // Paddle collisions
    if ((ball->x <= player->x + player->w && 
         ball->y + BALL_SIZE >= player->y && 
         ball->y <= player->y + player->h) || 
        (ball->x + BALL_SIZE >= ai->x && 
         ball->y + BALL_SIZE >= ai->y && 
         ball->y <= ai->y + ai->h)) {
        ball->vx = -ball->vx; // Bounce off paddles
    }
    
    // Reset if ball goes out of bounds
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->vx = -ball->vx; // Change direction upon reset
    }
}

void update_ai(Paddle* ai, Ball* ball) {
    if (ball->y < ai->y + ai->h / 2) {
        ai->y -= 5; // Move up
    } else if (ball->y > ai->y + ai->h / 2) {
        ai->y += 5; // Move down
    }

    // Prevent AI from going out of bounds
    if (ai->y < 0) {
        ai->y = 0;
    }
    if (ai->y > WINDOW_HEIGHT - PADDLE_HEIGHT) {
        ai->y = WINDOW_HEIGHT - PADDLE_HEIGHT;
    }
}

void render(SDL_Renderer* renderer, Paddle player, Paddle ai, Ball ball) {
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    // Draw player paddle
    SDL_Rect playerRect = {player.x, player.y, player.w, player.h};
    SDL_RenderFillRect(renderer, &playerRect);

    // Draw AI paddle
    SDL_Rect aiRect = {ai.x, ai.y, ai.w, ai.h};
    SDL_RenderFillRect(renderer, &aiRect);

    // Draw ball
    SDL_Rect ballRect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
    SDL_RenderFillRect(renderer, &ballRect);

    SDL_RenderPresent(renderer);
}

int main(int argc, char* argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Pong Game",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        WINDOW_WIDTH, WINDOW_HEIGHT,
        SDL_WINDOW_SHOWN);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle player, ai;
    Ball ball;
    initialize(&player, &ai, &ball);

    bool running = true;
    SDL_Event event;

    // Main game loop
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
            if (event.type == SDL_KEYDOWN) {
                if (event.key.keysym.sym == SDLK_ESCAPE) {
                    running = false; // Exit on Escape key
                }
            }
        }

        // Move player paddle with arrow keys
        const Uint8* state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP] && player.y > 0) {
            player.y -= 10; // Move up
        }
        if (state[SDL_SCANCODE_DOWN] && player.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
            player.y += 10; // Move down
        }

        update_ball(&ball, &player, &ai);
        update_ai(&ai, &ball);
        render(renderer, player, ai, ball);
        SDL_Delay(16); // Aim for ~60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}