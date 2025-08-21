//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define BOARD_SIZE 5
#define BALL_SIZE 1

typedef struct Ball {
    int x, y;
} Ball;

Ball ball;

void draw_board() {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (ball.x == i && ball.y == j) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void move_ball(int dx, int dy) {
    ball.x += dx;
    ball.y += dy;

    if (ball.x < 0 || ball.x >= BOARD_SIZE - 1) {
        ball.x = 0;
    }

    if (ball.y < 0 || ball.y >= BOARD_SIZE - 1) {
        ball.y = 0;
    }
}

int main() {
    ball.x = 2;
    ball.y = 2;

    draw_board();

    move_ball(1, 0);
    move_ball(1, 0);
    move_ball(1, 0);

    draw_board();

    return 0;
}