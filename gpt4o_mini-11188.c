//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: decentralized
#include <SDL2/SDL.h>
#include <stdbool.h>
#include <stdio.h>

#define WINDOW_WIDTH 640
#define WINDOW_HEIGHT 480
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 16
#define BRICK_WIDTH 60
#define BRICK_HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLS 10

typedef struct {
    float x, y;
    float dx, dy;
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    SDL_Rect rect;
    bool active;
} Brick;

Ball ball;
Paddle paddle;
Brick bricks[BRICK_ROWS][BRICK_COLS];

void init();
bool check_collision(SDL_Rect *a, SDL_Rect *b);
void handle_input(bool *running);
void update();
void render(SDL_Renderer *renderer);
void reset_game();

int main(void) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Game Clone", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    init();
    bool running = true;

    while (running) {
        handle_input(&running);
        update();
        render(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}

void init() {
    ball.x = WINDOW_WIDTH / 2 - BALL_SIZE / 2;
    ball.y = WINDOW_HEIGHT / 2 - BALL_SIZE / 2;
    ball.dx = 3.0f;
    ball.dy = -3.0f;

    paddle.x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2;
    paddle.y = WINDOW_HEIGHT - 50;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].rect.x = j * (BRICK_WIDTH + 5) + 35;
            bricks[i][j].rect.y = i * (BRICK_HEIGHT + 5) + 30;
            bricks[i][j].rect.w = BRICK_WIDTH;
            bricks[i][j].rect.h = BRICK_HEIGHT;
            bricks[i][j].active = true;
        }
    }
}

bool check_collision(SDL_Rect *a, SDL_Rect *b) {
    return SDL_HasIntersection(a, b);
}

void handle_input(bool *running) {
    SDL_Event e;
    while (SDL_PollEvent(&e)) {
        if (e.type == SDL_QUIT) {
            *running = false;
        }
    }

    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
        paddle.x -= 5.0f;
    }
    if (state[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) {
        paddle.x += 5.0f;
    }
}

void update() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x <= 0 || ball.x >= WINDOW_WIDTH - BALL_SIZE) {
        ball.dx = -ball.dx;
    }
    if (ball.y <= 0) {
        ball.dy = -ball.dy;
    }
    if (ball.y >= WINDOW_HEIGHT) {
        reset_game();
    }

    SDL_Rect ball_rect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
    SDL_Rect paddle_rect = {paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT};

    if (check_collision(&ball_rect, &paddle_rect)) {
        ball.dy = -ball.dy;
        ball.y = paddle.y - BALL_SIZE; // Position ball above paddle
    }

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                if (check_collision(&ball_rect, &bricks[i][j].rect)) {
                    ball.dy = -ball.dy;
                    bricks[i][j].active = false;
                }
            }
        }
    }
}

void render(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_Rect paddle_rect = {paddle.x, paddle.y, PADDLE_WIDTH, PADDLE_HEIGHT};
    SDL_RenderFillRect(renderer, &paddle_rect);

    SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
    SDL_Rect ball_rect = {ball.x, ball.y, BALL_SIZE, BALL_SIZE};
    SDL_RenderFillRect(renderer, &ball_rect);

    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            if (bricks[i][j].active) {
                SDL_RenderFillRect(renderer, &bricks[i][j].rect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

void reset_game() {
    ball.x = WINDOW_WIDTH / 2 - BALL_SIZE / 2;
    ball.y = WINDOW_HEIGHT / 2 - BALL_SIZE / 2;
    ball.dx = 3.0f;
    ball.dy = -3.0f;
    paddle.x = WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLS; j++) {
            bricks[i][j].active = true;
        }
    }
}