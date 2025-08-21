//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: thoughtful
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
#define BALL_SIZE 20

typedef struct Paddle {
    SDL_Rect rect;
    int speed;
} Paddle;

typedef struct Ball {
    SDL_Rect rect;
    int speedX;
    int speedY;
} Ball;

void initPaddle(Paddle *paddle, int x, int y) {
    paddle->rect.x = x;
    paddle->rect.y = y;
    paddle->rect.w = PADDLE_WIDTH;
    paddle->rect.h = PADDLE_HEIGHT;
    paddle->speed = 500; // Pixels per second
}

void initBall(Ball *ball) {
    ball->rect.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
    ball->rect.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
    ball->rect.w = BALL_SIZE;
    ball->rect.h = BALL_SIZE;
    ball->speedX = 400; // Pixels per second
    ball->speedY = 300; // Pixels per second
}

void handleInput(Paddle *paddle, float deltaTime) {
    const Uint8 *state = SDL_GetKeyboardState(NULL);

    if (state[SDL_SCANCODE_W] && paddle->rect.y > 0) {
        paddle->rect.y -= paddle->speed * deltaTime;
    }
    if (state[SDL_SCANCODE_S] && paddle->rect.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
        paddle->rect.y += paddle->speed * deltaTime;
    }
}

void updateAI(Paddle *aiPaddle, Ball *ball, float deltaTime) {
    // Move AI paddle to follow the ball
    if (ball->rect.y < aiPaddle->rect.y && aiPaddle->rect.y > 0) {
        aiPaddle->rect.y -= aiPaddle->speed * deltaTime;
    } else if (ball->rect.y > aiPaddle->rect.y && 
              aiPaddle->rect.y < WINDOW_HEIGHT - PADDLE_HEIGHT) {
        aiPaddle->rect.y += aiPaddle->speed * deltaTime;
    }
}

void updateBall(Ball *ball, float deltaTime) {
    ball->rect.x += ball->speedX * deltaTime;
    ball->rect.y += ball->speedY * deltaTime;

    // Collision with top and bottom
    if (ball->rect.y <= 0 || ball->rect.y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->speedY = -ball->speedY;
    }
}

void checkCollision(Ball *ball, Paddle *playerPaddle, Paddle *aiPaddle) {
    // Collision with paddles
    if (SDL_HasIntersection(&ball->rect, &playerPaddle->rect)) {
        ball->speedX = -ball->speedX;
    }
    if (SDL_HasIntersection(&ball->rect, &aiPaddle->rect)) {
        ball->speedX = -ball->speedX;
    }    

    // Reset ball when it goes out of bounds
    if (ball->rect.x < 0 || ball->rect.x > WINDOW_WIDTH) {
        ball->rect.x = (WINDOW_WIDTH - BALL_SIZE) / 2;
        ball->rect.y = (WINDOW_HEIGHT - BALL_SIZE) / 2;
        ball->speedX = (ball->speedX > 0) ? -400 : 400;
        ball->speedY = (rand() % 2) ? -300 : 300; // Random y direction
    }
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        fprintf(stderr, "Unable to initialize SDL: %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Window *window = SDL_CreateWindow("Pong Game",
                                          SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED,
                                          WINDOW_WIDTH,
                                          WINDOW_HEIGHT,
                                          SDL_WINDOW_SHOWN);

    if (!window) {
        fprintf(stderr, "Unable to create window: %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        fprintf(stderr, "Unable to create renderer: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return EXIT_FAILURE;
    }

    Paddle playerPaddle, aiPaddle;
    Ball ball;

    initPaddle(&playerPaddle, 50, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2);
    initPaddle(&aiPaddle, WINDOW_WIDTH - 50 - PADDLE_WIDTH, (WINDOW_HEIGHT - PADDLE_HEIGHT) / 2);
    initBall(&ball);

    int running = 1;
    float deltaTime = 0.0f;
    Uint32 lastTime = SDL_GetTicks();

    while (running) {
        Uint32 currentTime = SDL_GetTicks();
        deltaTime = (currentTime - lastTime) / 1000.0f;
        lastTime = currentTime;

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        handleInput(&playerPaddle, deltaTime);
        updateAI(&aiPaddle, &ball, deltaTime);
        updateBall(&ball, deltaTime);
        checkCollision(&ball, &playerPaddle, &aiPaddle);

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &playerPaddle.rect);
        SDL_RenderFillRect(renderer, &aiPaddle.rect);
        SDL_RenderFillRect(renderer, &ball.rect);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Approx. 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return EXIT_SUCCESS;
}