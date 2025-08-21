//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: modular
#include <SDL2/SDL.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 10
#define PADDLE_HEIGHT 100
#define BALL_SIZE 10
#define PADDLE_SPEED 6
#define BALL_SPEED 5

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, speedX, speedY;
} Ball;

void initSDL(SDL_Window **window, SDL_Renderer **renderer) {
    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
    } else {
        *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_SHOWN);
        if (*window == NULL) {
            printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        } else {
            *renderer = SDL_CreateRenderer(*window, -1, SDL_RENDERER_ACCELERATED);
            if (*renderer == NULL) {
                printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
            }
        }
    }
}

void drawPaddle(SDL_Renderer *renderer, Paddle *paddle) {
    SDL_Rect paddleRect = { paddle->x, paddle->y, paddle->width, paddle->height };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &paddleRect);
}

void drawBall(SDL_Renderer *renderer, Ball *ball) {
    SDL_Rect ballRect = { ball->x, ball->y, BALL_SIZE, BALL_SIZE };
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderFillRect(renderer, &ballRect);
}

void updatePaddle(Paddle *paddle, int up, int down) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[up] && paddle->y > 0) {
        paddle->y -= PADDLE_SPEED;
    }
    if (state[down] && paddle->y < WINDOW_HEIGHT - paddle->height) {
        paddle->y += PADDLE_SPEED;
    }
}

void updateBall(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    ball->x += ball->speedX;
    ball->y += ball->speedY;

    // Ball collision with top and bottom
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->speedY = -ball->speedY;
    }

    // Ball collision with paddles
    if ((ball->x <= playerPaddle->x + playerPaddle->width && ball->y + BALL_SIZE >= playerPaddle->y && ball->y <= playerPaddle->y + playerPaddle->height) ||
        (ball->x + BALL_SIZE >= aiPaddle->x && ball->y + BALL_SIZE >= aiPaddle->y && ball->y <= aiPaddle->y + aiPaddle->height)) {
        ball->speedX = -ball->speedX;
    }

    // Reset ball if it goes beyond paddles
    if (ball->x < 0 || ball->x > WINDOW_WIDTH) {
        ball->x = WINDOW_WIDTH / 2;
        ball->y = WINDOW_HEIGHT / 2;
        ball->speedX = (ball->speedX > 0 ? BALL_SPEED : -BALL_SPEED);
    }
}

void updateAI(Paddle *aiPaddle, Ball *ball) {
    if (ball->y < aiPaddle->y) {
        aiPaddle->y -= PADDLE_SPEED;
    } else if (ball->y > aiPaddle->y + aiPaddle->height) {
        aiPaddle->y += PADDLE_SPEED;
    }

    // Ensure the AI paddle stays within window bounds
    if (aiPaddle->y < 0) {
        aiPaddle->y = 0;
    } else if (aiPaddle->y > WINDOW_HEIGHT - aiPaddle->height) {
        aiPaddle->y = WINDOW_HEIGHT - aiPaddle->height;
    }
}

int main(int argc, char *argv[]) {
    SDL_Window *window = NULL;
    SDL_Renderer *renderer = NULL;
    
    initSDL(&window, &renderer);

    Paddle playerPaddle = { 20, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Paddle aiPaddle = { WINDOW_WIDTH - 30, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Ball ball = { WINDOW_WIDTH / 2, WINDOW_HEIGHT / 2, BALL_SPEED, BALL_SPEED };

    int running = 1;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        updatePaddle(&playerPaddle, SDL_SCANCODE_UP, SDL_SCANCODE_DOWN);
        updateAI(&aiPaddle, &ball);
        updateBall(&ball, &playerPaddle, &aiPaddle);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        drawPaddle(renderer, &playerPaddle);
        drawPaddle(renderer, &aiPaddle);
        drawBall(renderer, &ball);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}