//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: unmistakable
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

Ball ball;

void init_ball() {
    ball.x = rand() % BOARD_SIZE;
    ball.y = rand() % BOARD_SIZE;
    ball.dx = rand() % 2 ? 1 : -1;
    ball.dy = rand() % 2 ? 1 : -1;
}

void move_ball() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y <= 0) {
        ball.dy *= -1;
    }
}

void draw_ball() {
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
    init_ball();

    for (int i = 0; i < 100; i++) {
        move_ball();
        draw_ball();
    }

    return 0;
}