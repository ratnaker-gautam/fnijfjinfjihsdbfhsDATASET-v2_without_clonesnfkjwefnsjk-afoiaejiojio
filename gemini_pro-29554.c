//GEMINI-pro DATASET v1.0 Category: Pong Game with AI Opponent ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 24

typedef struct {
    float x, y;
    float dx, dy;
    float radius;
} Ball;

typedef struct {
    float x, y;
    float width, height;
} Paddle;

void initBall(Ball *ball) {
    ball->x = WIDTH / 2;
    ball->y = HEIGHT / 2;
    ball->dx = 2;
    ball->dy = 2;
    ball->radius = 1;
}

void initPaddle(Paddle *paddle) {
    paddle->x = 10;
    paddle->y = HEIGHT / 2 - paddle->height / 2;
    paddle->width = 2;
    paddle->height = 4;
}

void moveBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x < 0 || ball->x > WIDTH) {
        ball->dx = -ball->dx;
    }

    if (ball->y < 0 || ball->y > HEIGHT) {
        ball->dy = -ball->dy;
    }
}

void movePaddle(Paddle *paddle, float y) {
    paddle->y = y;

    if (paddle->y < 0) {
        paddle->y = 0;
    } else if (paddle->y + paddle->height > HEIGHT) {
        paddle->y = HEIGHT - paddle->height;
    }
}

int checkCollision(Ball *ball, Paddle *paddle) {
    float dx = ball->x - paddle->x;
    float dy = ball->y - paddle->y;

    if (dx < 0 || dx > paddle->width) {
        return 0;
    }

    if (dy < 0 || dy > paddle->height) {
        return 0;
    }

    return 1;
}

void aiPaddle(Paddle *paddle, Ball *ball) {
    float y = ball->y - paddle->y - paddle->height / 2;

    if (y < 0) {
        y = 0;
    } else if (y + paddle->height > HEIGHT) {
        y = HEIGHT - paddle->height;
    }

    paddle->y = y;
}

void draw(Ball *ball, Paddle *paddle) {
    system("clear");

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == (int)ball->y && j == (int)ball->x) {
                printf("O");
            } else if (i >= (int)paddle->y && i < (int)(paddle->y + paddle->height) && j == (int)paddle->x) {
                printf("|");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    Paddle paddle;

    initBall(&ball);
    initPaddle(&paddle);

    while (1) {
        draw(&ball, &paddle);

        if (checkCollision(&ball, &paddle)) {
            ball.dx = -ball.dx;
            ball.dy += (rand() % 3 - 1) * 0.2;
        }

        aiPaddle(&paddle, &ball);

        moveBall(&ball);
        movePaddle(&paddle, 0);
    }

    return 0;
}