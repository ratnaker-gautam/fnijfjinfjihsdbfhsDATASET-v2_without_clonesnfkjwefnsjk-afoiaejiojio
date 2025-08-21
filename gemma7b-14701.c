//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void drawBoard(Ball *ball) {
    int i, j;
    for (i = 0; i < BOARD_SIZE; i++) {
        for (j = 0; j < BOARD_SIZE; j++) {
            if (ball->x == i && ball->y == j) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveBall(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;
    if (ball->x >= BOARD_SIZE - BALL_SIZE || ball->x <= 0) {
        ball->dx *= -1;
    }
    if (ball->y >= BOARD_SIZE - BALL_SIZE || ball->y <= 0) {
        ball->dy *= -1;
    }
}

int main() {
    Ball ball;
    ball.x = 2;
    ball.y = 2;
    ball.dx = 1;
    ball.dy = 1;

    drawBoard(&ball);

    while (1) {
        moveBall(&ball);
        drawBoard(&ball);
        sleep(1);
    }

    return 0;
}