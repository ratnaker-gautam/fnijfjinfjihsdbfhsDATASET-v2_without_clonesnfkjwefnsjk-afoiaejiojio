//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BALLS 5
#define WALL_WIDTH 50
#define WALL_HEIGHT 20

typedef struct Ball {
    int x, y, dx, dy;
} Ball;

Ball balls[MAX_BALLS];

void initialize_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % WALL_WIDTH;
        balls[i].y = rand() % WALL_HEIGHT;
        balls[i].dx = rand() % 3 - 1;
        balls[i].dy = rand() % 3 - 1;
    }
}

void update_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x += balls[i].dx * 0.05;
        balls[i].y += balls[i].dy * 0.05;

        if (balls[i].x < 0 || balls[i].x >= WALL_WIDTH) {
            balls[i].dx *= -1;
        }

        if (balls[i].y < 0 || balls[i].y >= WALL_HEIGHT) {
            balls[i].dy *= -1;
        }
    }
}

void draw_balls() {
    for (int i = 0; i < MAX_BALLS; i++) {
        printf("o ");
    }
    printf("\n");
}

int main() {
    initialize_balls();
    update_balls();
    draw_balls();

    return 0;
}