//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 21
#define BALL_SIZE 5

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void initialize_ball(Ball *ball) {
    ball->x = BOARD_SIZE / 2;
    ball->y = BOARD_SIZE / 2;
    ball->dx = rand() % 2 ? 1 : -1;
    ball->dy = rand() % 2 ? 1 : -1;
}

void move_ball(Ball *ball) {
    ball->x += ball->dx * 0.01;
    ball->y += ball->dy * 0.01;
}

void draw_board(Ball *ball) {
    system("clear");
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            if (x == ball->x && y == ball->y) {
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
    initialize_ball(&ball);

    while (1) {
        move_ball(&ball);
        draw_board(&ball);

        if (ball.x < 0 || ball.x >= BOARD_SIZE) {
            ball.dx *= -1;
        }
        if (ball.y < 0 || ball.y >= BOARD_SIZE) {
            ball.dy *= -1;
        }

        if (ball.x == BOARD_SIZE / 2 && ball.y == BOARD_SIZE / 2) {
            break;
        }
    }

    return 0;
}