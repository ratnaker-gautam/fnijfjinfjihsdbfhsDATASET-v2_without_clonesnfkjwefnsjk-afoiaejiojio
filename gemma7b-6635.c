//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x, y;
} Ball;

Ball ball;

void drawBoard() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void moveBall(int dx, int dy) {
    ball.x += dx;
    ball.y += dy;

    if (ball.x < 0 || ball.x >= BOARD_SIZE - BALL_SIZE) {
        ball.x = 0;
    } else if (ball.x >= BOARD_SIZE - BALL_SIZE) {
        ball.x = BOARD_SIZE - BALL_SIZE - 1;
    }

    if (ball.y < 0) {
        ball.y = 0;
    } else if (ball.y >= BOARD_SIZE - BALL_SIZE) {
        ball.y = BOARD_SIZE - BALL_SIZE - 1;
    }
}

int main() {
    ball.x = 1;
    ball.y = 1;

    drawBoard();

    moveBall(1, 0);
    drawBoard();

    moveBall(1, 1);
    drawBoard();

    moveBall(-1, 0);
    drawBoard();

    return 0;
}