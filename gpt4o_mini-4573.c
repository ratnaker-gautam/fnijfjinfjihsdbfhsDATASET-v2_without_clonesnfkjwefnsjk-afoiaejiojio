//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: surprised
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

const int WIDTH = 800;
const int HEIGHT = 600;

typedef struct {
    float x, y;
    float width, height;
} Paddle;

typedef struct {
    float x, y;
    float size;
    float speedX, speedY;
} Ball;

void initGame(Paddle *player, Paddle *ai, Ball *ball) {
    player->x = 50.0f;
    player->y = HEIGHT / 2 - 50.0f;
    player->width = 10.0f;
    player->height = 100.0f;

    ai->x = WIDTH - 60.0f;
    ai->y = HEIGHT / 2 - 50.0f;
    ai->width = 10.0f;
    ai->height = 100.0f;

    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->size = 10.0f;
    ball->speedX = 0.3f;
    ball->speedY = 0.3f;
}

void movePaddle(Paddle *paddle, float deltaY) {
    paddle->y += deltaY;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y + paddle->height > HEIGHT) paddle->y = HEIGHT - paddle->height;
}

void moveBall(Ball *ball) {
    ball->x += ball->speedX;
    ball->y += ball->speedY;

    if (ball->y < 0 || ball->y + ball->size > HEIGHT) {
        ball->speedY = -ball->speedY;
    }
}

int checkCollision(Paddle *paddle, Ball *ball) {
    return (ball->x < paddle->x + paddle->width &&
            ball->x + ball->size > paddle->x &&
            ball->y < paddle->y + paddle->height &&
            ball->y + ball->size > paddle->y);
}

void updateAI(Paddle *ai, Ball *ball) {
    if (ball->y + ball->size / 2 < ai->y + ai->height / 2) {
        ai->y -= 0.5f;
    } else if (ball->y + ball->size / 2 > ai->y + ai->height / 2) {
        ai->y += 0.5f;
    }
    if (ai->y < 0) ai->y = 0;
    if (ai->y + ai->height > HEIGHT) ai->y = HEIGHT - ai->height;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game!", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);
    
    Paddle player, ai;
    Ball ball;
    initGame(&player, &ai, &ball);

    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP: movePaddle(&player, -10); break;
                    case SDLK_DOWN: movePaddle(&player, 10); break;
                }
            }
        }

        updateAI(&ai, &ball);
        moveBall(&ball);

        if (checkCollision(&player, &ball)) {
            ball.speedX = -ball.speedX;
            ball.x = player.x + player.width; // Move ball outside paddle
        } else if (checkCollision(&ai, &ball)) {
            ball.speedX = -ball.speedX;
            ball.x = ai.x - ball.size; // Move ball outside paddle
        }

        if (ball.x < 0 || ball.x > WIDTH) {
            // Reset position if ball goes out of bounds
            ball.x = WIDTH / 2;
            ball.y = HEIGHT / 2;
            ball.speedX = (ball.speedX > 0) ? -0.3f : 0.3f; // Reverse speed
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_Rect playerRect = { (int)player.x, (int)player.y, (int)player.width, (int)player.height };
        SDL_Rect aiRect = { (int)ai.x, (int)ai.y, (int)ai.width, (int)ai.height };
        SDL_Rect ballRect = { (int)ball.x, (int)ball.y, (int)ball.size, (int)ball.size };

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