//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: interoperable
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

void initialize_ball(Ball *ball) {
    ball->x = rand() % BOARD_SIZE;
    ball->y = rand() % BOARD_SIZE;
    ball->dx = (rand() % 2) - 1;
    ball->dy = (rand() % 2) - 1;
}

void move_ball(Ball *ball) {
    ball->x += ball->dx;
    ball->y += ball->dy;

    if (ball->x < 0 || ball->x >= BOARD_SIZE) {
        ball->dx *= -1;
    }

    if (ball->y < 0 || ball->y >= BOARD_SIZE) {
        ball->dy *= -1;
    }
}

int main() {
    srand(time(NULL));

    Ball ball;
    initialize_ball(&ball);

    while (1) {
        move_ball(&ball);

        // Draw the board and the ball
        // (This code would normally draw the game board and the ball on the screen)

        // Check if the ball has hit a border
        if (ball.x < 0 || ball.x >= BOARD_SIZE || ball.y < 0 || ball.y >= BOARD_SIZE) {
            break;
        }
    }

    return 0;
}