//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: high level of detail
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 20
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15

typedef struct {
    int x, y;
    int width, height;
} Paddle;

typedef struct {
    int x, y;
    int size;
    int x_velocity, y_velocity;
} Ball;

void init_paddle(Paddle *paddle, int x, int y) {
    paddle->x = x;
    paddle->y = y;
    paddle->width = PADDLE_WIDTH;
    paddle->height = PADDLE_HEIGHT;
}

void init_ball(Ball *ball, int x, int y) {
    ball->x = x;
    ball->y = y;
    ball->size = BALL_SIZE;
    ball->x_velocity = 5;
    ball->y_velocity = 5;
}

void move_paddle(Paddle *paddle, int dy) {
    paddle->y += dy;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > WINDOW_HEIGHT - paddle->height) paddle->y = WINDOW_HEIGHT - paddle->height;
}

void move_ball(Ball *ball) {
    ball->x += ball->x_velocity;
    ball->y += ball->y_velocity;

    // Ball collision with top and bottom walls
    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - ball->size) {
        ball->y_velocity = -ball->y_velocity;
    }
}

bool check_collision(Paddle *paddle, Ball *ball) {
    return (ball->x < paddle->x + paddle->width &&
            ball->x + ball->size > paddle->x &&
            ball->y < paddle->y + paddle->height &&
            ball->y + ball->size > paddle->y);
}

void ai_move(Paddle *ai_paddle, Ball *ball) {
    // Simple AI that follows the ball
    if (ball->y > ai_paddle->y + ai_paddle->height / 2) {
        move_paddle(ai_paddle, 5); // move down
    } else {
        move_paddle(ai_paddle, -5); // move up
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);

    SDL_Window *window = SDL_CreateWindow("Pong Game with AI",
                                          SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
                                          WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player1, ai_paddle;
    Ball ball;
    init_paddle(&player1, 50, (WINDOW_HEIGHT / 2) - (PADDLE_HEIGHT / 2));
    init_paddle(&ai_paddle, WINDOW_WIDTH - 70, (WINDOW_HEIGHT / 2) - (PADDLE_HEIGHT / 2));
    init_ball(&ball, (WINDOW_WIDTH / 2) - (BALL_SIZE / 2), (WINDOW_HEIGHT / 2) - (BALL_SIZE / 2));

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }
        
        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_UP]) {
            move_paddle(&player1, -10);
        }
        if (state[SDL_SCANCODE_DOWN]) {
            move_paddle(&player1, 10);
        }

        move_ball(&ball);
        ai_move(&ai_paddle, &ball);

        // Check for collisions
        if (check_collision(&player1, &ball) || check_collision(&ai_paddle, &ball)) {
            ball.x_velocity = -ball.x_velocity; // Reverse direction on paddle hit
        }

        // Clear the screen
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Draw paddles
        SDL_Rect player1_rect = {player1.x, player1.y, player1.width, player1.height};
        SDL_Rect ai_rect = {ai_paddle.x, ai_paddle.y, ai_paddle.width, ai_paddle.height};
        SDL_RenderFillRect(renderer, &player1_rect);
        SDL_RenderFillRect(renderer, &ai_rect);

        // Draw ball
        SDL_Rect ball_rect = {ball.x, ball.y, ball.size, ball.size};
        SDL_RenderFillRect(renderer, &ball_rect);

        // Present the renderer
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Basic frame rate control
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}