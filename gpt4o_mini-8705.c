//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: futuristic
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>

#define WIDTH 800
#define HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 10
#define BALL_SPEED_X 6
#define BALL_SPEED_Y 4

typedef struct {
    int x, y, width, height;
} Paddle;

typedef struct {
    int x, y, speedX, speedY;
} Ball;

void reset_ball(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->speedX = (rand() % 2 == 0 ? 1 : -1) * BALL_SPEED_X;
    ball->speedY = (rand() % 2 == 0 ? 1 : -1) * BALL_SPEED_Y;
}

void ai_move(Paddle *ai, Ball *ball) {
    if (ball->y < ai->y) {
        ai->y -= PADDLE_SPEED;
    } else if (ball->y > ai->y + ai->height) {
        ai->y += PADDLE_SPEED;
    }
    
    // Keep the AI paddle within bounds
    if (ai->y < 0) ai->y = 0;
    if (ai->y > HEIGHT - ai->height) ai->y = HEIGHT - ai->height;
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Futuristic Pong", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, WIDTH, HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player = {20, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};
    Paddle ai = {WIDTH - 20 - PADDLE_WIDTH, HEIGHT / 2 - PADDLE_HEIGHT / 2, PADDLE_WIDTH, PADDLE_HEIGHT};

    Ball ball;
    reset_ball(&ball);

    SDL_Event event;
    int running = 1;
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W] && player.y > 0) {
            player.y -= PADDLE_SPEED;
        }
        if (state[SDL_SCANCODE_S] && player.y < HEIGHT - player.height) {
            player.y += PADDLE_SPEED;
        }

        ai_move(&ai, &ball);

        // Move the ball
        ball.x += ball.speedX;
        ball.y += ball.speedY;

        // Ball collision with top and bottom
        if (ball.y <= 0 || ball.y >= HEIGHT - BALL_SIZE) {
            ball.speedY = -ball.speedY;
        }

        // Ball collision with paddles
        if ((ball.x <= player.x + player.width && ball.y + BALL_SIZE >= player.y && ball.y <= player.y + player.height) ||
            (ball.x + BALL_SIZE >= ai.x && ball.y + BALL_SIZE >= ai.y && ball.y <= ai.y + ai.height)) {
            ball.speedX = -ball.speedX;
        }

        // Reset ball if it goes beyond paddles
        if (ball.x < 0 || ball.x > WIDTH) {
            reset_ball(&ball);
        }

        // Rendering
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_Rect playerRect = {player.x, player.y, player.width, player.height};
        SDL_Rect aiRect = {ai.x, ai.y, ai.width, ai.height};
        SDL_Rect ballRect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderFillRect(renderer, &playerRect);
        SDL_RenderFillRect(renderer, &aiRect);
        SDL_RenderFillRect(renderer, &ballRect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}