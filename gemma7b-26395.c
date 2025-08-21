//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: sophisticated
#include <stdlib.h>
#include <stdio.h>

#define MAP_SIZE 10
#define BALL_SIZE 5

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void drawMap() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void updateBall() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= MAP_SIZE - BALL_SIZE || ball.x < 0) {
        ball.dx *= -1;
    }

    if (ball.y >= MAP_SIZE - BALL_SIZE || ball.y < 0) {
        ball.dy *= -1;
    }
}

int main() {
    ball.x = 5;
    ball.y = 5;
    ball.dx = 1;
    ball.dy = 1;

    while (1) {
        drawMap();
        updateBall();

        if (ball.x == 0 || ball.x == MAP_SIZE - BALL_SIZE) {
            ball.dy *= -1;
        }

        if (ball.y == 0 || ball.y == MAP_SIZE - BALL_SIZE) {
            ball.dx *= -1;
        }

        sleep(1);
    }

    return 0;
}