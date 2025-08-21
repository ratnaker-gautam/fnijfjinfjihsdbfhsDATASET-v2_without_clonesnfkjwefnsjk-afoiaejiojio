//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WIDTH 80
#define HEIGHT 20
#define BALL_RADIUS 2
#define GRAVITY 0.1

typedef struct {
    float x, y, vx, vy;
} Ball;

Ball balls[10];

void init() {
    for (int i = 0; i < 10; i++) {
        balls[i].x = rand() % WIDTH;
        balls[i].y = rand() % HEIGHT;
        balls[i].vx = rand() % 5 - 2.5;
        balls[i].vy = rand() % 5 - 2.5;
    }
}

void draw() {
    for (int i = 0; i < 10; i++) {
        printf(".");
        if (balls[i].x < 0 || balls[i].x >= WIDTH || balls[i].y < 0 || balls[i].y >= HEIGHT) {
            balls[i].vx = -balls[i].vx;
        }
        if (balls[i].y >= HEIGHT) {
            balls[i].vy -= GRAVITY;
        }
        balls[i].x += balls[i].vx;
        balls[i].y += balls[i].vy;
        int row = balls[i].y / 2;
        int col = balls[i].x / 2;
        if (row >= 0 && row < HEIGHT && col >= 0 && col < WIDTH) {
            putchar('O');
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        draw();
        system("clear");
        fflush(stdout);
        usleep(100000);
    }
    return 0;
}