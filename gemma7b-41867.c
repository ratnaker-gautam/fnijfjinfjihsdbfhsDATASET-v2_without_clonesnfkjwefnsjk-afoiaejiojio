//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void initialize_board(Ball *ball) {
    ball->x = rand() % BOARD_SIZE;
    ball->y = rand() % BOARD_SIZE;
    ball->dx = rand() % 2 - 1;
    ball->dy = rand() % 2 - 1;
}

void draw_board(Ball *ball) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (i == ball->x && j == ball->y) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Ball ball;
    initialize_board(&ball);
    draw_board(&ball);

    while (1) {
        // Move the ball
        ball.x += ball.dx;
        ball.y += ball.dy;

        // Check if the ball has hit a border
        if (ball.x < 0 || ball.x >= BOARD_SIZE) {
            ball.dx *= -1;
        }
        if (ball.y < 0 || ball.y >= BOARD_SIZE) {
            ball.dy *= -1;
        }

        // Draw the board again
        draw_board(&ball);

        // Sleep for a while
        sleep(1);
    }

    return 0;
}