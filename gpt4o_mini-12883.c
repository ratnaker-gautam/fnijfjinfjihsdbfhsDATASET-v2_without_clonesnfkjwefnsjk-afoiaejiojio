//GPT-4o-mini DATASET v1.0 Category: Pong Game with AI Opponent ; Style: random
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 15
#define PADDLE_HEIGHT 100
#define BALL_SIZE 15
#define PADDLE_SPEED 5
#define BALL_SPEED_X 5
#define BALL_SPEED_Y 5

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, vx, vy, size;
} Ball;

void initialize_paddle(Paddle *paddle, int x, int y) {
    paddle->x = x;
    paddle->y = y;
    paddle->w = PADDLE_WIDTH;
    paddle->h = PADDLE_HEIGHT;
}

void initialize_ball(Ball *ball, int x, int y) {
    ball->x = x;
    ball->y = y;
    ball->vx = BALL_SPEED_X;
    ball->vy = BALL_SPEED_Y;
    ball->size = BALL_SIZE;
}

void move_paddle(Paddle *paddle, int direction) {
    paddle->y += direction * PADDLE_SPEED;
    if (paddle->y < 0) paddle->y = 0;
    if (paddle->y > WINDOW_HEIGHT - PADDLE_HEIGHT) paddle->y = WINDOW_HEIGHT - PADDLE_HEIGHT;
}

void update_ball(Ball *ball) {
    ball->x += ball->vx;
    ball->y += ball->vy;

    if (ball->y <= 0 || ball->y >= WINDOW_HEIGHT - BALL_SIZE) {
        ball->vy = -ball->vy;
    }
}

bool check_collision(Paddle paddle, Ball ball) {
    return ball.x < paddle.x + paddle.w &&
           ball.x + ball.size > paddle.x &&
           ball.y < paddle.y + paddle.h &&
           ball.y + ball.size > paddle.y;
}

void ai_move(Paddle *ai, Ball ball) {
    if (ball.y < ai->y) {
        move_paddle(ai, -1);
    } else {
        move_paddle(ai, 1);
    }
}

void reset_ball(Ball *ball) {
    ball->x = WINDOW_WIDTH / 2 - BALL_SIZE / 2;
    ball->y = WINDOW_HEIGHT / 2 - BALL_SIZE / 2;
    ball->vx = ball->vx < 0 ? -BALL_SPEED_X : BALL_SPEED_X;
    ball->vy = (rand() % 2 ? 1 : -1) * BALL_SPEED_Y;
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Pong Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                             WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, 0);

    Paddle player, ai;
    Ball ball;
    initialize_paddle(&player, 30, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2);
    initialize_paddle(&ai, WINDOW_WIDTH - 30 - PADDLE_WIDTH, WINDOW_HEIGHT / 2 - PADDLE_HEIGHT / 2);
    initialize_ball(&ball, WINDOW_WIDTH / 2 - BALL_SIZE / 2, WINDOW_HEIGHT / 2 - BALL_SIZE / 2);

    bool running = true;
    SDL_Event event;

    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = false;
            }
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W]) move_paddle(&player, -1);
        if (state[SDL_SCANCODE_S]) move_paddle(&player, 1);

        ai_move(&ai, ball);
        update_ball(&ball);

        if (check_collision(player, ball) || check_collision(ai, ball)) {
            ball.vx = -ball.vx;
        }

        // Reset if the ball goes past paddles
        if (ball.x < 0 || ball.x > WINDOW_WIDTH) {
            reset_ball(&ball);
        }

        // Drawing
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Clear screen
        SDL_RenderClear(renderer);

        // Draw paddles
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_Rect player_rect = {player.x, player.y, player.w, player.h};
        SDL_Rect ai_rect = {ai.x, ai.y, ai.w, ai.h};
        SDL_Rect ball_rect = {ball.x, ball.y, ball.size, ball.size};

        SDL_RenderFillRect(renderer, &player_rect);
        SDL_RenderFillRect(renderer, &ai_rect);
        SDL_RenderFillRect(renderer, &ball_rect);

        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Approx. 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}