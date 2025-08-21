//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: Linus Torvalds
#include <SDL2/SDL.h>
#include <stdbool.h>

#define SCREEN_WIDTH 800
#define SCREEN_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 15
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 25
#define BRICKS_PER_ROW (SCREEN_WIDTH / BRICK_WIDTH)
#define BRICK_ROWS 5

typedef struct {
    SDL_Rect rect;
    bool isActive;
} Brick;

typedef struct {
    SDL_Rect rect;
    int dx, dy; // Delta x and y for ball movement
} Ball;

typedef struct {
    SDL_Rect rect;
} Paddle;

void initializeBricks(Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_PER_ROW; j++) {
            bricks[i][j].rect.x = j * BRICK_WIDTH;
            bricks[i][j].rect.y = i * BRICK_HEIGHT;
            bricks[i][j].rect.w = BRICK_WIDTH;
            bricks[i][j].rect.h = BRICK_HEIGHT;
            bricks[i][j].isActive = true;
        }
    }
}

void moveBall(Ball *ball) {
    ball->rect.x += ball->dx;
    ball->rect.y += ball->dy;

    // Bounce off walls
    if (ball->rect.x <= 0 || ball->rect.x >= SCREEN_WIDTH - BALL_SIZE) {
        ball->dx = -ball->dx;
    }
    if (ball->rect.y <= 0) {
        ball->dy = -ball->dy;
    }
}

bool checkCollision(SDL_Rect *rectA, SDL_Rect *rectB) {
    return SDL_HasIntersection(rectA, rectB);
}

void checkBrickCollision(Ball *ball, Brick bricks[BRICK_ROWS][BRICKS_PER_ROW]) {
    for (int i = 0; i < BRICK_ROWS; i++) {
        for (int j = 0; j < BRICKS_PER_ROW; j++) {
            if (bricks[i][j].isActive && checkCollision(&ball->rect, &bricks[i][j].rect)) {
                bricks[i][j].isActive = false;
                ball->dy = -ball->dy;
            }
        }
    }
}

void checkPaddleCollision(Ball *ball, Paddle *paddle) {
    if (checkCollision(&ball->rect, &paddle->rect)) {
        ball->dy = -ball->dy;
        ball->rect.y = paddle->rect.y - BALL_SIZE; // Prevent the ball from sticking
    }
}

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Breakout Clone", SDL_WINDOWPOS_CENTERED,
                                          SDL_WINDOWPOS_CENTERED, SCREEN_WIDTH,
                                          SCREEN_HEIGHT, SDL_WINDOW_SHOWN);
    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    Paddle paddle = { .rect = { SCREEN_WIDTH / 2 - PADDLE_WIDTH / 2, SCREEN_HEIGHT - 50, PADDLE_WIDTH, PADDLE_HEIGHT } };
    Ball ball = { .rect = { SCREEN_WIDTH / 2 - BALL_SIZE / 2, SCREEN_HEIGHT - 100, BALL_SIZE, BALL_SIZE }, .dx = 4, .dy = -4 };
    Brick bricks[BRICK_ROWS][BRICKS_PER_ROW];
    
    initializeBricks(bricks);
    
    bool running = true;
    SDL_Event event;
    
    while (running) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        const Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.rect.x > 0) {
            paddle.rect.x -= 5;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.rect.x < SCREEN_WIDTH - PADDLE_WIDTH) {
            paddle.rect.x += 5;
        }

        moveBall(&ball);
        checkBrickCollision(&ball, bricks);
        checkPaddleCollision(&ball, &paddle);
        
        if (ball.rect.y >= SCREEN_HEIGHT) {
            running = false; // Game over if ball falls below the screen
        }

        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
        for (int i = 0; i < BRICK_ROWS; i++)
            for (int j = 0; j < BRICKS_PER_ROW; j++)
                if (bricks[i][j].isActive)
                    SDL_RenderFillRect(renderer, &bricks[i][j].rect);
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &paddle.rect);
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);
        SDL_RenderFillRect(renderer, &ball.rect);
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16); // Roughly 60 FPS
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}