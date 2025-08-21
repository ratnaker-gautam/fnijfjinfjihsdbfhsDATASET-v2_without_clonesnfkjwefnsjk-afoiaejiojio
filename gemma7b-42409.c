//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: minimalist
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 10

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void initialize() {
    srand(time(NULL));
    ball.x = rand() % BOARD_SIZE;
    ball.y = rand() % BOARD_SIZE;
    ball.dx = rand() % 2 - 1;
    ball.dy = rand() % 2 - 1;
}

void update() {
    ball.x += ball.dx * 0.05;
    ball.y += ball.dy * 0.05;

    if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y >= BOARD_SIZE - BALL_SIZE || ball.y <= 0) {
        ball.dy *= -1;
    }
}

void draw() {
    // Draw the ball
    for (int x = ball.x; x < ball.x + BALL_SIZE; x++) {
        for (int y = ball.y; y < ball.y + BALL_SIZE; y++) {
            printf("%c ", '*');
        }
        printf("\n");
    }

    // Draw the border
    for (int x = 0; x < BOARD_SIZE; x++) {
        for (int y = 0; y < BOARD_SIZE; y++) {
            if (x == 0 || x == BOARD_SIZE - 1) {
                printf("%c ", '-');
            } else if (y == 0 || y == BOARD_SIZE - 1) {
                printf("%c ", '|');
            } else {
                printf("%c ", ' ');
            }
        }
        printf("\n");
    }
}

int main() {
    initialize();

    while (1) {
        update();
        draw();

        if (ball.x >= BOARD_SIZE - BALL_SIZE || ball.x <= 0) {
            printf("Game Over!");
            break;
        }
    }

    return 0;
}