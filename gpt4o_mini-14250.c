//GPT-4o-mini DATASET v1.0 Category: Breakout Game Clone ; Style: shape shifting
#include <SDL2/SDL.h>
#include <SDL2/SDL_opengl.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600
#define PADDLE_WIDTH 100
#define PADDLE_HEIGHT 20
#define BALL_SIZE 20
#define BRICK_WIDTH 75
#define BRICK_HEIGHT 20
#define MAX_BRICKS 50

typedef struct {
    float x, y;
    float dx, dy;
    int shape; // 0:circle, 1:square, 2:triangle
} Ball;

typedef struct {
    float x, y;
} Paddle;

typedef struct {
    float x, y;
    bool active;
} Brick;

void initBricks(Brick bricks[], int *brickCount) {
    *brickCount = 0;
    for (int row = 0; row < 5; row++) {
        for (int col = 0; col < 10; col++) {
            if (*brickCount >= MAX_BRICKS) return;
            bricks[*brickCount].x = col * (BRICK_WIDTH + 5) + 35;
            bricks[*brickCount].y = row * (BRICK_HEIGHT + 5) + 30;
            bricks[*brickCount].active = true;
            (*brickCount)++;
        }
    }
}

void drawBall(Ball *ball) {
    if (ball->shape == 0) { // Circle
        glBegin(GL_TRIANGLE_FAN);
        for (int i = 0; i <= 20; i++) {
            float angle = 2.0f * 3.14159f * (float)i / 20;
            glVertex2f(ball->x + BALL_SIZE * 0.5f * cos(angle), ball->y + BALL_SIZE * 0.5f * sin(angle));
        }
        glEnd();
    } else if (ball->shape == 1) { // Square
        glBegin(GL_QUADS);
        glVertex2f(ball->x, ball->y);
        glVertex2f(ball->x + BALL_SIZE, ball->y);
        glVertex2f(ball->x + BALL_SIZE, ball->y + BALL_SIZE);
        glVertex2f(ball->x, ball->y + BALL_SIZE);
        glEnd();
    } else if (ball->shape == 2) { // Triangle
        glBegin(GL_TRIANGLES);
        glVertex2f(ball->x + BALL_SIZE / 2, ball->y);
        glVertex2f(ball->x, ball->y + BALL_SIZE);
        glVertex2f(ball->x + BALL_SIZE, ball->y + BALL_SIZE);
        glEnd();
    }
}

void drawPaddle(Paddle *paddle) {
    glBegin(GL_QUADS);
    glVertex2f(paddle->x, paddle->y);
    glVertex2f(paddle->x + PADDLE_WIDTH, paddle->y);
    glVertex2f(paddle->x + PADDLE_WIDTH, paddle->y + PADDLE_HEIGHT);
    glVertex2f(paddle->x, paddle->y + PADDLE_HEIGHT);
    glEnd();
}

void drawBricks(Brick bricks[], int brickCount) {
    for (int i = 0; i < brickCount; i++) {
        if (bricks[i].active) {
            glBegin(GL_QUADS);
            glVertex2f(bricks[i].x, bricks[i].y);
            glVertex2f(bricks[i].x + BRICK_WIDTH, bricks[i].y);
            glVertex2f(bricks[i].x + BRICK_WIDTH, bricks[i].y + BRICK_HEIGHT);
            glVertex2f(bricks[i].x, bricks[i].y + BRICK_HEIGHT);
            glEnd();
        }
    }
}

int main(int argc, char *argv[]) {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window *window = SDL_CreateWindow("Shape Shifter Breakout Game", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_WIDTH, WINDOW_HEIGHT, SDL_WINDOW_OPENGL);
    SDL_GLContext glContext = SDL_GL_CreateContext(window);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    Ball ball = {WINDOW_WIDTH / 2, WINDOW_HEIGHT - 60, 4.0f, -4.0f, 0}; // Initial shape is a circle
    Paddle paddle = {WINDOW_WIDTH / 2 - PADDLE_WIDTH / 2, WINDOW_HEIGHT - PADDLE_HEIGHT - 20};
    Brick bricks[MAX_BRICKS];
    int brickCount;
    initBricks(bricks, &brickCount);
    
    bool running = true;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
        }

        Uint8 *state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_LEFT] && paddle.x > 0) {
            paddle.x -= 8;
        }
        if (state[SDL_SCANCODE_RIGHT] && paddle.x < WINDOW_WIDTH - PADDLE_WIDTH) {
            paddle.x += 8;
        }

        ball.x += ball.dx;
        ball.y += ball.dy;

        // Ball Collision
        if (ball.x <= 0 || ball.x >= WINDOW_WIDTH - BALL_SIZE) {
            ball.dx = -ball.dx;
        }
        if (ball.y <= 0) {
            ball.dy = -ball.dy;
        }
        if (ball.y >= WINDOW_HEIGHT) {
            running = false; // Ball fell off
        }

        // Paddle collision
        if (ball.x + BALL_SIZE > paddle.x && ball.x < paddle.x + PADDLE_WIDTH &&
            ball.y + BALL_SIZE > paddle.y && ball.y < paddle.y + PADDLE_HEIGHT) {
            ball.dy = -ball.dy;
            ball.shape = rand() % 3; // Change shape upon paddle hit
        }

        // Brick collision
        for (int i = 0; i < brickCount; i++) {
            if (bricks[i].active &&
                ball.x + BALL_SIZE > bricks[i].x && ball.x < bricks[i].x + BRICK_WIDTH &&
                ball.y + BALL_SIZE > bricks[i].y && ball.y < bricks[i].y + BRICK_HEIGHT) {
                bricks[i].active = false;
                ball.dy = -ball.dy;
                ball.shape = rand() % 3; // Change shape upon brick hit
                break;
            }
        }

        // Rendering
        glClear(GL_COLOR_BUFFER_BIT);
        drawBall(&ball);
        drawPaddle(&paddle);
        drawBricks(bricks, brickCount);
        SDL_GL_SwapWindow(window);

        SDL_Delay(16); // Roughly 60 fps
    }

    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}