//GEMINI-pro DATASET v1.0 Category: Breakout Game Clone ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 25

typedef struct {
    int x, y;
    int dx, dy;
    int color;
} Ball;

typedef struct {
    int x, y;
    int width, height;
    int color;
} Brick;

typedef struct {
    int x, y;
    int width, height;
    int color;
    int dx;
} Paddle;

Ball ball;
Brick bricks[100];
Paddle paddle;

void init() {
    srand(time(NULL));

    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 2;
    ball.dx = 1;
    ball.dy = -1;
    ball.color = rand() % 256;

    for (int i = 0; i < 100; i++) {
        bricks[i].x = rand() % (WIDTH - 10) + 1;
        bricks[i].y = rand() % (HEIGHT - 10) + 1;
        bricks[i].width = 10;
        bricks[i].height = 10;
        bricks[i].color = rand() % 256;
    }

    paddle.x = WIDTH / 2;
    paddle.y = HEIGHT - 1;
    paddle.width = 100;
    paddle.height = 10;
    paddle.color = 255;
    paddle.dx = 0;
}

void update() {
    // Update ball position
    ball.x += ball.dx;
    ball.y += ball.dy;

    // Check for collisions with walls
    if (ball.x < 0 || ball.x > WIDTH) {
        ball.dx *= -1;
    }
    if (ball.y < 0) {
        ball.dy *= -1;
    }
    if (ball.y > HEIGHT) {
        init();
    }

    // Check for collisions with paddle
    if (ball.x >= paddle.x && ball.x <= paddle.x + paddle.width && ball.y == paddle.y - 1) {
        ball.dy *= -1;
    }

    // Check for collisions with bricks
    for (int i = 0; i < 100; i++) {
        if (ball.x >= bricks[i].x && ball.x <= bricks[i].x + bricks[i].width && ball.y >= bricks[i].y && ball.y <= bricks[i].y + bricks[i].height) {
            ball.dy *= -1;
            bricks[i].color = 0;
        }
    }

    // Update paddle position
    paddle.x += paddle.dx;

    // Check for collisions with walls
    if (paddle.x < 0) {
        paddle.x = 0;
        paddle.dx = 0;
    }
    if (paddle.x > WIDTH - paddle.width) {
        paddle.x = WIDTH - paddle.width;
        paddle.dx = 0;
    }
}

void draw() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1) {
                printf("#");
            } else if (j == 0 || j == WIDTH - 1) {
                printf("|");
            } else if (ball.x == j && ball.y == i) {
                printf("O");
            } else if (paddle.x <= j && paddle.x + paddle.width >= j && paddle.y == i) {
                printf("=");
            } else {
                for (int k = 0; k < 100; k++) {
                    if (bricks[k].x <= j && bricks[k].x + bricks[k].width >= j && bricks[k].y <= i && bricks[k].y + bricks[k].height >= i) {
                        printf(".");
                    }
                }
                if (printf("\n") == EOF)
                    exit(1);
            }
        }
    }
}

int main() {
    init();

    while (1) {
        update();
        draw();
    }

    return 0;
}