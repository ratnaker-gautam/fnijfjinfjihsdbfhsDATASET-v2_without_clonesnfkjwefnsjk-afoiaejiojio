//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 10
#define HEIGHT 20

#define BALL_SIZE 10

#define BORDER_SIZE 2

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void initialize() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT - 1;
    ball.dx = rand() % 2 - 1;
    ball.dy = -1;
}

void move_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x + BALL_SIZE >= WIDTH || ball.x <= BORDER_SIZE) {
        ball.dx *= -1;
    }

    if (ball.y <= BORDER_SIZE) {
        ball.dy *= -1;
    }
}

void draw_ball() {
    for (int x = ball.x - BALL_SIZE / 2; x <= ball.x + BALL_SIZE / 2; x++) {
        for (int y = ball.y - BALL_SIZE / 2; y <= ball.y + BALL_SIZE / 2; y++) {
            printf("o ");
        }

        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        move_ball();
        draw_ball();

        if (ball.y >= HEIGHT - 1) {
            printf("Game Over!\n");
            break;
        }

        sleep(1);
    }

    return 0;
}