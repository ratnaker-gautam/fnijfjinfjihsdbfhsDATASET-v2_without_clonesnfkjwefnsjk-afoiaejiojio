//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

#define MAX_BALLS 10
#define BALL_SIZE 20

typedef struct Ball {
    int x, y;
    int direction_x, direction_y;
} Ball;

Ball balls[MAX_BALLS];

void initialize_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % 1000;
        balls[i].y = rand() % 1000;
        balls[i].direction_x = rand() % 2 - 1;
        balls[i].direction_y = rand() % 2 - 1;
    }
}

void move_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x += balls[i].direction_x * 5;
        balls[i].y += balls[i].direction_y * 5;

        if (balls[i].x < 0 || balls[i].x > 1000) {
            balls[i].direction_x *= -1;
        }

        if (balls[i].y < 0 || balls[i].y > 1000) {
            balls[i].direction_y *= -1;
        }
    }
}

void draw_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        printf("o");
        printf(" ");
        printf("(");
        printf("%d, %d)", balls[i].x, balls[i].y);
        printf(")\n");
    }
}

int main() {
    initialize_balls();
    move_balls();
    draw_balls();

    return 0;
}