//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: high level of detail
#include <SDL2/SDL.h>
#include <SDL2/SDL_timer.h>
#include <stdio.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 30
#define BRICKS_PER_ROW 10
#define BRICK_ROWS 5

typedef struct {
    float x, y;
    float dx, dy;
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    float x, y;
    bool is_active;
} Brick;

void init_bricks(Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            bricks[row][col].x = col * (BRICK_WIDTH + 5) + 30;
            bricks[row][col].y = row * (BRICK_HEIGHT + 5) + 30;
            bricks[row][col].is_active = true;
        }
    }
}

void draw_bricks(SDL_Renderer* renderer, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            if (bricks[row][col].is_active) {
                SDL_Rect brick_rect = {
                    (int)bricks[row][col].x,
                    (int)bricks[row][col].y,
                    BRICK_WIDTH,
                    BRICK_HEIGHT
                };
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255); // Red
                SDL_RenderFillRect(renderer, &brick_rect);
                SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black
                SDL_RenderDrawRect(renderer, &brick_rect);
            }
        }
    }
}

void reset_ball(Ball* ball) {
    ball->x = SCREEN_WIDTH / 2;
    ball->y = SCREEN_HEIGHT / 2;
    ball->dx = (float)((rand() % 2) * 2 - 1); // Random direction
    ball->dy = -1.0f;
}

void draw_ball(SDL_Renderer* renderer, Ball* ball) {
    SDL_Rect ball_rect = {
        (int)(ball->x),
        (int)(ball->y),
        BALL_SIZE,
        BALL_SIZE
    };
    SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255); // Green
    SDL_RenderFillRect(renderer, &ball_rect);
}

void draw_paddle(SDL_Renderer* renderer, Paddle* paddle) {
    SDL_Rect paddle_rect = {
        (int)(paddle->x),
        (int)(paddle->y),
        PADDLE_WIDTH,
        PADDLE_HEIGHT
    };
    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255); // Blue
    SDL_RenderFillRect(renderer, &paddle_rect);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // Black
    SDL_RenderDrawRect(renderer, &paddle_rect);
}

bool check_collision(Ball* ball, Paddle* paddle) {
    if (ball->x + BALL_SIZE >= paddle->x && ball->x <= paddle->x + PADDLE_WIDTH &&
        ball->y + BALL_SIZE >= paddle->y && ball->y <= paddle->y + PADDLE_HEIGHT) {
        return true;
    }
    return false;
}

void update_ball(Ball* ball, Paddle* paddle, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW], int* score) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    // Collision with walls
    if (ball->x <= 0 || ball->x + BALL_SIZE >= SCREEN_WIDTH) {
        ball->dx = -ball->dx; // Reverse X direction
    }
    if (ball->y <= 0) {
        ball->dy = -ball->dy; // Reverse Y direction
    }

    // Collision with paddle
    if (check_collision(ball, paddle)) {
        ball->dy = -ball->dy;
        ball->y = paddle->y - BALL_SIZE; // Position ball above paddle
    }

    // Collision with bricks
    for (int row = 0; row < BRICK_ROWS; row++) {
        for (int col = 0; col < BRICKS_PER_ROW; col++) {
            Brick* brick = &bricks[row][col];
            if (brick->is_active) {
                if (ball->x + BALL_SIZE >= brick->x && ball->x <= brick->x + BRICK_WIDTH &&
                    ball->y + BALL_SIZE >= brick->y && ball->y <= brick->y + BRICK_HEIGHT) {
                    brick->is_active = false;
                    ball->dy = -ball->dy; // Reverse Y direction
                    (*score)++;
                }
            }
        }
    }

    // Check if ball fell below paddle
    if (ball->y >= SCREEN_HEIGHT) {
        reset_ball(ball); // Reset ball position
    }
}

int main(int argc, char* argv[]) {
    SDL_Window* window = NULL;
    SDL_Renderer* renderer = NULL;

    if (SDL_Init(SDL_INIT_VIDEO) < 0) {
        printf("SDL could not initialize! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    window = SDL_CreateWindow("Breakout Game Clone", SDL_WINDOWPOS_UNDEFINED,
                              SDL_WINDOWPOS_UNDEFINED, SCREEN_WIDTH, SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    if (window == NULL) {
        printf("Window could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (renderer == NULL) {
        printf("Renderer could not be created! SDL_Error: %s\n", SDL_GetError());
        return 1;
    }

    Paddle paddle = {SCREEN_WIDTH / 2.0f - PADDLE_WIDTH / 2.0f, SCREEN_HEIGHT - 40};
    Ball ball;
    reset_ball(&ball);
    Brick bricks[BRICK_ROWS][BRICKS_PER_ROW];
    init_bricks(bricks);
    int score = 0;

    bool quit = false;
    SDL_Event event;
    while (!quit) {
        while (SDL_PollEvent(&event) != 0) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
        }

        const Uint8* current_key_states = SDL_GetKeyboardState(NULL);
        if (current_key_states[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 5.0f; // Move paddle left
        }
        if (current_key_states[SDL_SCANCODE_RIGHT] && paddle.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.x += 5.0f; // Move paddle right
        }

        update_ball(&ball, &paddle, bricks, &score);

        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255); // Clear screen
        SDL_RenderClear(renderer);
        draw_bricks(renderer, bricks);
        draw_ball(renderer, &ball);
        draw_paddle(renderer, &paddle);
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 frames per second
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}