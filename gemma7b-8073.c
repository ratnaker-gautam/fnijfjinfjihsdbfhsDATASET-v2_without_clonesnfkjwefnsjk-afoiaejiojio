//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball balls[BALL_SIZE];

void initialize_balls() {
    for (int i = 0; i < BALL_SIZE; i++) {
        balls[i].x = rand() % BOARD_SIZE;
        balls[i].y = rand() % BOARD_SIZE;
        balls[i].dx = rand() % 3 - 1;
        balls[i].dy = rand() % 3 - 1;
    }
}

void update_balls() {
    for (int i = 0; i < BALL_SIZE; i++) {
        balls[i].x += balls[i].dx;
        balls[i].y += balls[i].dy;

        if (balls[i].x >= BOARD_SIZE - 1 || balls[i].x <= 0) {
            balls[i].dx *= -1;
        }

        if (balls[i].y >= BOARD_SIZE - 1 || balls[i].y <= 0) {
            balls[i].dy *= -1;
        }
    }
}

void draw_board() {
    for (int y = 0; y < BOARD_SIZE; y++) {
        for (int x = 0; x < BOARD_SIZE; x++) {
            for (int i = 0; i < BALL_SIZE; i++) {
                if (balls[i].x == x && balls[i].y == y) {
                    printf("o ");
                } else {
                    printf(". ");
                }
            }
            printf("\n");
        }
    }
}

int main() {
    initialize_balls();

    while (1) {
        update_balls();
        draw_board();

        if (balls[0].x == balls[0].y) {
            printf("Game Over!\n");
            break;
        }

        sleep(1);
    }

    return 0;
}