//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: systematic
#include <SDL2/SDL.h>
#include <stdbool.h>

#define WIDTH 800
#define HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, size;
    int velX, velY;
} Ball;

void movePaddle(Paddle *paddle, int yChange) {
    paddle->y += yChange;
    if (paddle->y < 0) {
        paddle->y = 0;
    }
    if (paddle->y > HEIGHT - PADDLE_HEIGHT) {
        paddle->y = HEIGHT - PADDLE_HEIGHT;
    }
}

void moveBall(Ball *ball) {
    ball->x += ball->velX;
    ball->y += ball->velY;
}

bool checkCollision(Paddle paddle, Ball ball) {
    return (
        ball.x < paddle.x + paddle.w &&
        ball.x + ball.size > paddle.x &&
        ball.y < paddle.y + paddle.h &&
        ball.y + ball.size > paddle.y
    );
}

void resetBall(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->velX = (ball->velX > 0 ? -5 : 5);
    ball->velY = (rand() % 3 - 1);
}

int main(int argc, char *argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Paddle player = { 20, (HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Paddle ai = { WIDTH - 20 - PADDLE_WIDTH, (HEIGHT - PADDLE_HEIGHT) / 2, PADDLE_WIDTH, PADDLE_HEIGHT };
    Ball ball = { WIDTH / 2, HEIGHT / 2, BALL_SIZE, 5, 3 };
    
    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *keyState = SDL_GetKeyboardState(NULL);
        if (keyState[SDL_SCANCODE_W]) {
            movePaddle(&player, -10);
        }
        if (keyState[SDL_SCANCODE_S]) {
            movePaddle(&player, 10);
        }

        moveBall(&ball);

        // AI movement
        if (ball.y < ai.y) {
            movePaddle(&ai, -5);
        } 
        else if (ball.y > ai.y + PADDLE_HEIGHT) {
            movePaddle(&ai, 5);
        }

        // Ball bouncing
        if (ball.y < 0 || ball.y > HEIGHT - BALL_SIZE) {
            ball.velY = -ball.velY;
        }

        if (checkCollision(player, ball) || checkCollision(ai, ball)) {
            ball.velX = -ball.velX;
        }

        if (ball.x < 0 || ball.x > WIDTH) {
            resetBall(&ball);
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect playerRect = { player.x, player.y, player.w, player.h };
        SDL_Rect aiRect = { ai.x, ai.y, ai.w, ai.h };
        SDL_Rect ballRect = { ball.x, ball.y, ball.size, ball.size };

        SDL_RenderFillRect(renderer, &playerRect);
        SDL_RenderFillRect(renderer, &aiRect);
        SDL_RenderFillRect(renderer, &ballRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}