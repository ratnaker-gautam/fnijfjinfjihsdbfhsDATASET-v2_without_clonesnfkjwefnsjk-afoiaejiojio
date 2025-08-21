//Gemma-7B DATASET v1.0 Category: Breakout Game Clone ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_BALLS 5
#define WALL_SIZE 20

typedef struct Ball {
    int x;
    int y;
    int dx;
    int dy;
} Ball;

void initialize_balls(Ball *balls) {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x = rand() % WALL_SIZE;
        balls[i].y = rand() % WALL_SIZE;
        balls[i].dx = rand() % 3 - 1;
        balls[i].dy = rand() % 3 - 1;
    }
}

void move_balls(Ball *balls) {
    for (int i = 0; i < MAX_BALLS; i++) {
        balls[i].x += balls[i].dx * 0.05;
        balls[i].y += balls[i].dy * 0.05;

        if (balls[i].x >= WALL_SIZE - 1 || balls[i].x <= 0) {
            balls[i].dx *= -1;
        }
        if (balls[i].y >= WALL_SIZE - 1 || balls[i].y <= 0) {
            balls[i].dy *= -1;
        }
    }
}

void draw_balls(Ball *balls) {
    for (int i = 0; i < MAX_BALLS; i++) {
        printf("%c%c ", balls[i].x, balls[i].y);
    }
    printf("\n");
}

int main() {
    Ball balls[MAX_BALLS];
    initialize_balls(balls);

    for (int i = 0; i < 100; i++) {
        move_balls(balls);
        draw_balls(balls);
    }

    return 0;
}