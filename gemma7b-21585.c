//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAP_SIZE 5
#define BALL_SIZE 2

typedef struct Ball {
    int x;
    int y;
} Ball;

Ball ball;

void initialize() {
    ball.x = MAP_SIZE / 2;
    ball.y = MAP_SIZE / 2;
}

void draw_map() {
    for (int y = 0; y < MAP_SIZE; y++) {
        for (int x = 0; x < MAP_SIZE; x++) {
            if (x == ball.x && y == ball.y) {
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

    if (ball.x < 0 || ball.x >= MAP_SIZE) {
        ball.x = MAP_SIZE / 2;
    }

    if (ball.y < 0 || ball.y >= MAP_SIZE) {
        ball.y = MAP_SIZE / 2;
    }
}

int main() {
    initialize();

    int direction = 1;

    while (1) {
        draw_map();

        switch (direction) {
            case 1:
                move_ball(1, 0);
                break;
            case 2:
                move_ball(-1, 0);
                break;
            case 3:
                move_ball(0, 1);
                break;
            case 4:
                move_ball(0, -1);
                break;
        }

        sleep(1);
    }

    return 0;
}