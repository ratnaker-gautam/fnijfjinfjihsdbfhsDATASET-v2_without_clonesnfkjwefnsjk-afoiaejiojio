//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: safe
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10
#define PADDLE_SPEED 7
#define BALL_SPEED 5

typedef struct {
    SDL_Rect rect;
    int speed;
} Paddle;

typedef struct {
    SDL_Rect rect;
    int speedX;
    int speedY;
} Ball;

void movePaddle(Paddle *paddle, int direction) {
    paddle->rect.y += direction * paddle->speed;
    if (paddle->rect.y < 0) paddle->rect.y = 0;
    if (paddle->rect.y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle->rect.y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

void moveBall(Ball *ball) {
    ball->rect.x += ball->speedX;
    ball->rect.y += ball->speedY;

    // Bounce off top and bottom walls
    if (ball->rect.y <= 0 || ball->rect.y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->speedY = -ball->speedY;
    }
}

bool checkCollision(SDL_Rect a, SDL_Rect b) {
    return SDL_HasIntersection(&a, &b);
}

void runGame() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game with AI", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle player = { { 20, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT }, PADDLE_SPEED };
    Paddle ai = { { WINDOW_WIDTH - 30, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT }, PADDLE_SPEED };
    Ball ball = { { (WINDOW_WIDTH - BALL_SIZE) / 2, (WINDOW_HEIGHT - BALL_SIZE) / 2, BALL_SIZE, BALL_SIZE }, BALL_SPEED, BALL_SPEED };

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP]) movePaddle(&player, -1);
        if (state[SDL_SCANCODE_DOWN]) movePaddle(&player, 1);

        // AI movement
        if (ai.rect.y < ball.rect.y) movePaddle(&ai, 1);
        else if (ai.rect.y + PADDLE_HEIGHT > ball.rect.y) movePaddle(&ai, -1);

        moveBall(&ball);

        // Check for ball collision with paddles
        if (checkCollision(ball.rect, player.rect) || checkCollision(ball.rect, ai.rect)) {
            ball.speedX = -ball.speedX; // Reverse ball's horizontal direction
        }

        // Reset ball if it goes off screen
        if (ball.rect.x < 0 || ball.rect.x > WINDOW_WIDTH) {
            ball.rect.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
            ball.rect.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
            ball.speedX = BALL_SPEED;
            ball.speedY = BALL_SPEED;
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &player.rect);
        SDL_RenderFillRect(renderer, &ai.rect);
        SDL_RenderFillRect(renderer, &ball.rect);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
}

int main(int argc, char *argv[]) {
    runGame();
    return 0;
}