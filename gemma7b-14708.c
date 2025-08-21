//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: curious
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

#define MAP_SIZE 20
#define BLOCK_SIZE 20
#define BALL_SIZE 5

typedef struct Ball {
    int x, y;
    int dx, dy;
} Ball;

Ball ball;

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
                printf("O ");
            } else if (x == 0 || x == MAP_SIZE - 1) {
                printf("|| ");
            } else if (y == 0) {
                printf("--- ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

void update_ball() {
    ball.x += ball.dx;
    ball.y += ball.dy;

    if (ball.x >= MAP_SIZE - BALL_SIZE || ball.x <= 0) {
        ball.dx *= -1;
    }

    if (ball.y >= MAP_SIZE - BALL_SIZE || ball.y <= 0) {
        ball.dy *= -1;
    }
}

int main() {
    ball.x = MAP_SIZE / 2;
    ball.y = MAP_SIZE - 1;
    ball.dx = 1;
    ball.dy = -1;

    srand(time(NULL));

    while (1) {
        update_ball();
        draw_map();

        if (ball.x == 0 || ball.x == MAP_SIZE - 1) {
            ball.dy *= -1;
        }

        if (ball.y == 0) {
            ball.dx *= -1;
        }

        if (ball.x == ball.y) {
            break;
        }

        sleep(0.1);
    }

    printf("Game Over!\n");

    return 0;
}