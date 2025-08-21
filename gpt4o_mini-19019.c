//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: accurate
#include <SDL2/SDL.h>
#include <stdio.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_HEIGHT 80
#define PADDLE_WIDTH 20
#define BALL_SIZE 20

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, vx, vy;
} Ball;

void movePaddle(Paddle *paddle, int up, int down) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[up] && paddle->y > 0) {
        paddle->y -= 5; // Move up
    }
    if (state[down] && paddle->y < SCREEN_HEIGHT - paddle->h) {
        paddle->y += 5; // Move down
    }
}

void moveBall(Ball *ball, Paddle *paddle1, Paddle *paddle2) {
    ball->x += ball->vx;
    ball->y += ball->vy;
    
    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= SCREEN_HEIGHT - BALL_SIZE) {
        ball->vy = -ball->vy; // change direction
    }

    // Ball collision with paddles
    if (SDL_HasIntersection(&(SDL_Rect){ball->x, ball->y, BALL_SIZE, BALL_SIZE}, 
                            &(SDL_Rect){paddle1->x, paddle1->y, paddle1->w, paddle1->h}) ||
        SDL_HasIntersection(&(SDL_Rect){ball->x, ball->y, BALL_SIZE, BALL_SIZE}, 
                            &(SDL_Rect){paddle2->x, paddle2->y, paddle2->w, paddle2->h})) {
        ball->vx = -ball->vx; // change direction
    }
}

void aiMovePaddle(Paddle *paddle, Ball *ball) {
    if (ball->y < paddle->y && paddle->y > 0) {
        paddle->y -= 3; // AI moves up
    } else if (ball->y > paddle->y + paddle->h && paddle->y < SCREEN_HEIGHT - paddle->h) {
        paddle->y += 3; // AI moves down
    }
}

void render(SDL_Renderer *renderer, Paddle *paddle1, Paddle *paddle2, Ball *ball) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Set background color
    SDL_RenderClear(renderer);
    
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Set paddle color
    SDL_Rect paddleRect1 = {paddle1->x, paddle1->y, paddle1->w, paddle1->h};
    SDL_Rect paddleRect2 = {paddle2->x, paddle2->y, paddle2->w, paddle2->h};
    SDL_RenderFillRect(renderer, &paddleRect1);
    SDL_RenderFillRect(renderer, &paddleRect2);
    
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Set ball color
    SDL_Rect ballRect = {ball->x, ball->y, BALL_SIZE, BALL_SIZE};
    SDL_RenderFillRect(renderer, &ballRect);
    
    SDL_RenderPresent(renderer);
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    
    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 
                                          SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    Paddle paddle1 = {50, (SCREEN_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle paddle2 = {SCREEN_WIDTH - 50 - PADDLE_WIDTH, (SCREEN_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Ball ball = {SCREEN_WIDTH / 2 - BALL_SIZE / 2, SCREEN_HEIGHT / 2 - BALL_SIZE / 2, 5, 5};
    
    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        movePaddle(&paddle1, SDL_SCANCODE_W, SDL_SCANCODE_S);
        aiMovePaddle(&paddle2, &ball);
        moveBall(&ball, &paddle1, &paddle2);
        render(renderer, &paddle1, &paddle2, &ball);
        
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}