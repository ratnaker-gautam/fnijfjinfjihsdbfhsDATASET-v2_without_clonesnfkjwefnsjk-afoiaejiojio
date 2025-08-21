//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: systematic
#include <SDL2/SDL.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 10
#define BALL_SPEED 5

typedef struct {
    SDL_Rect rect;
    int speed;
} Paddle;

typedef struct {
    SDL_Rect rect;
    int speedX, speedY;
} Ball;

void movePaddle(Paddle *paddle, int dy) {
    paddle->rect.y += dy;
    if (paddle->rect.y < 0) paddle->rect.y = 0;
    if (paddle->rect.y > WINDOW_HEIGHT - PADDLE_HEIGHT) 
        paddle->rect.y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

void moveBall(Ball *ball) {
    ball->rect.x += ball->speedX;
    ball->rect.y += ball->speedY;

    // Ball collision with top and bottom
    if (ball->rect.y <= 0 || ball->rect.y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->speedY = -ball->speedY;
    }
}

bool checkCollision(SDL_Rect a, SDL_Rect b) {
    return SDL_HasIntersection(&a, &b) != 0;
}

void resetBall(Ball *ball) {
    ball->rect.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball->rect.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
    ball->speedX = (ball->speedX > 0) ? -BALL_SPEED : BALL_SPEED; // Change direction
    ball->speedY = BALL_SPEED; // Default downward
}

void aiMovement(Paddle *aiPaddle, Ball *ball) {
    if (ball->rect.y < aiPaddle->rect.y) {
        movePaddle(aiPaddle, -PADDLE_SPEED);
    } else if (ball->rect.y > aiPaddle->rect.y + PADDLE_HEIGHT) {
        movePaddle(aiPaddle, PADDLE_SPEED);
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game",
                                           SDL_WINDOWPOS_CENTERED,
                                           SDL_WINDOWPOS_CENTERED,
                                           WINDOW_WIDTH, WINDOW_HEIGHT,
                                           SDL_WINDOW_SHOWN);
    
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    Paddle playerPaddle = {{50, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT}, PADDLE_SPEED};
    Paddle aiPaddle = {{WINDOW_WIDTH - 65, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT}, PADDLE_SPEED};
    Ball ball = {{(WINDOW_WIDTH - BALL_SIZE) / 2, (WINDOW_HEIGHT - BALL_SIZE) / 2, BALL_SIZE, BALL_SIZE}, BALL_SPEED, BALL_SPEED};
    
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }

            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                    case SDLK_UP:
                        movePaddle(&playerPaddle, -PADDLE_SPEED);
                        break;
                    case SDLK_DOWN:
                        movePaddle(&playerPaddle, PADDLE_SPEED);
                        break;
                }
            }
        }

        moveBall(&ball);
        aiMovement(&aiPaddle, &ball);

        // Check for ball collision with paddles
        if (checkCollision(ball.rect, playerPaddle.rect) || checkCollision(ball.rect, aiPaddle.rect)) {
            ball.speedX = -ball.speedX; // Reverse the ball's direction
        }

        // Reset ball if it goes out of bounds
        if (ball.rect.x < 0 || ball.rect.x > WINDOW_WIDTH) {
            resetBall(&ball);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &playerPaddle.rect);
        SDL_RenderFillRect(renderer, &aiPaddle.rect);
        SDL_RenderFillRect(renderer, &ball.rect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}