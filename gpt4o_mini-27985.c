//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: systematic
#include <SDL2/SDL.h>
#include <stdbool.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 10
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 20
#define BRICK_ROWS 5
#define BRICK_COLUMNS 10

typedef struct {
    int x, y, w, h;
} Paddle;

typedef struct {
    int x, y, w, h;
    int dx, dy;
    bool active;
} Ball;

typedef struct {
    int x, y, w, h;
    bool active;
} Brick;

Paddle paddle;
Ball ball;
Brick bricks[BRICK_ROWS][BRICK_COLUMNS];

void init() {
    paddle.x = (WINDOW_WIDTH - PADDLE_WIDTH) / 2;
    paddle.y = WINDOW_HEIGHT - PADDLE_HEIGHT - 10;
    paddle.w = PADDLE_WIDTH;
    paddle.h = PADDLE_HEIGHT;

    ball.x = WINDOW_WIDTH / 2;
    ball.y = WINDOW_HEIGHT / 2;
    ball.w = BALL_SIZE;
    ball.h = BALL_SIZE;
    ball.dx = 5;
    ball.dy = -5;
    ball.active = true;

    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            bricks[i][j].x = j * (BRICK_WIDTH + 10) + 30;
            bricks[i][j].y = i * (BRICK_HEIGHT + 10) + 30;
            bricks[i][j].w = BRICK_WIDTH;
            bricks[i][j].h = BRICK_HEIGHT;
            bricks[i][j].active = true;
        }
    }
}

void resetBall() {
    ball.x = WINDOW_WIDTH / 2;
    ball.y = WINDOW_HEIGHT / 2;
    ball.dx = 5;
    ball.dy = -5;
}

void handleEvents(bool *running) {
    SDL_Event event;
    while (SDL_PollEvent(&event)) {
        if (event.type == SDL_QUIT) {
            *running = false;
        }
    }

    const Uint8 *state = SDL_GetKeyboardState(NULL);
    if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
        paddle.x -= 10;
    }
    if (state[SDL_SCANCODE_RIGHT] && (paddle.x < WINDOW_WIDTH - PADDLE_WIDTH)) {
        paddle.x += 10;
    }
}

void update() {
    if (ball.active) {
        ball.x += ball.dx;
        ball.y += ball.dy;

        if (ball.x <= 0 || ball.x >= WINDOW_WIDTH - BALL_SIZE) {
            ball.dx = -ball.dx;
        }
        if (ball.y <= 0) {
            ball.dy = -ball.dy;
        }
        if (ball.y >= WINDOW_HEIGHT) {
            resetBall();
        }

        // Paddle collision
        if (ball.x + BALL_SIZE >= paddle.x && ball.x <= paddle.x + PADDLE_WIDTH &&
            ball.y + BALL_SIZE >= paddle.y) {
            ball.dy = -ball.dy;
            ball.y = paddle.y - BALL_SIZE;
        }

        // Brick collision
        for (int i = 0; i < BRICK_ROWS; i++) {
            for (int j = 0; j < BRICK_COLUMNS; j++) {
                if (bricks[i][j].active) {
                    if (ball.x + BALL_SIZE >= bricks[i][j].x && ball.x <= bricks[i][j].x + BRICK_WIDTH &&
                        ball.y + BALL_SIZE >= bricks[i][j].y && ball.y <= bricks[i][j].y + BRICK_HEIGHT) {
                        ball.dy = -ball.dy;
                        bricks[i][j].active = false;
                    }
                }
            }
        }
    }
}

void render(SDL_Renderer *renderer) {
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Paddle
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_Rect paddleRect = {paddle.x, paddle.y, paddle.w, paddle.h};
    SDL_RenderFillRect(renderer, &paddleRect);

    // Ball
    if (ball.active) {
        SDL_Rect ballRect = {ball.x, ball.y, ball.w, ball.h};
        SDL_RenderFillRect(renderer, &ballRect);
    }

    // Bricks
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICK_COLUMNS; j++) {
            if (bricks[i][j].active) {
                SDL_Rect brickRect = {bricks[i][j].x, bricks[i][j].y, bricks[i][j].w, bricks[i][j].h};
                SDL_RenderFillRect(renderer, &brickRect);
            }
        }
    }

    SDL_RenderPresent(renderer);
}

int main() {
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        return 1;
    }

    SDL_Window *window = SDL_CreateWindow("Breakout Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, 0);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    init();
    
    bool running = true;
    while (running) {
        handleEvents(&running);
        update();
        render(renderer);
        SDL_Delay(16);  // ~60 FPS
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}