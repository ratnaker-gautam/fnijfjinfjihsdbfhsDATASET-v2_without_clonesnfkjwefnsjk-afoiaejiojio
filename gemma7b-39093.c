//Gemma-7B DATASET v1.0 Category: Pong Game with AI Opponent ; Style: unmistakable
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define WIDTH 640
#define HEIGHT 480

#define BALL_SIZE 20

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void init_ball() {
    ball.x = WIDTH / 2;
    ball.y = HEIGHT / 2;
    ball.dx = rand() % 2 ? 1 : -1;
    ball.dy = rand() % 2 ? 1 : -1;
}

void update_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x >= WIDTH - BALL_SIZE || ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y >= HEIGHT - BALL_SIZE || ball.y <= 0) {
        ball.dy *= -1;
    }
}

void draw_ball() {
    printf("*\n");
    for (int y = ball.y; y < ball.y + BALL_SIZE; y++) {
        for (int x = ball.x; x < ball.x + BALL_SIZE; x++) {
            printf("* ");
        }
        printf("\n");
    }
}

int main() {
    init_ball();

    while (1) {
        update_ball();
        draw_ball();

        if (ball.x >= WIDTH - BALL_SIZE) {
            printf("You lose!\n");
            break;
        }

        if (ball.x <= 0) {
            printf("You win!\n");
            break;
        }

        sleep(0.1);
    }

    return 0;
}