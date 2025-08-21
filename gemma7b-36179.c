//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 3

typedef struct Ball {
    int x;
    int y;
} Ball;

Ball ball;

void initializeBall() {
    ball.x = BOARD_SIZE / 2;
    ball.y = BOARD_SIZE - 1;
}

void moveBall() {
    int direction = rand() % 4;

    switch (direction) {
        case 0:
            ball.x--;
            break;
        case 1:
            ball.x++;
            break;
        case 2:
            ball.y--;
            break;
        case 3:
            ball.y++;
            break;
    }
}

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

int main() {
    initializeBall();

    for (int i = 0; i < 100; i++) {
        moveBall();
        drawBoard();
    }

    return 0;
}