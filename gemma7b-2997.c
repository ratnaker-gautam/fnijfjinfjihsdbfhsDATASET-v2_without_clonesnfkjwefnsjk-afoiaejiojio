//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void initialize_ball() {
    ball.x = rand() % BOARD_SIZE;
    ball.y = rand() % BOARD_SIZE;
    ball.dx = rand() % 2 - 1;
    ball.dy = rand() % 2 - 1;
}

void move_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x < 0) {
        ball.dx *= -1;
    }

    if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y < 0) {
        ball.dy *= -1;
    }
}

void draw_board() {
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
    initialize_ball();

    while (1) {
        move_ball();
        draw_board();

        if (ball.x == 0 || ball.x == BOARD_SIZE - BALL_SIZE) {
            printf("Game Over!\n");
            break;
        }
    }

    return 0;
}