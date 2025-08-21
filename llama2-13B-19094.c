//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.8
#define WORLD_WIDTH 1000
#define WORLD_HEIGHT 1000

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Object;

Object balls[10];

void init() {
    int i;
    for (i = 0; i < 10; i++) {
        balls[i].x = (float)rand() / RAND_MAX * WORLD_WIDTH;
        balls[i].y = (float)rand() / RAND_MAX * WORLD_HEIGHT;
        balls[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        balls[i].vy = (float)rand() / RAND_MAX * 2 - 1;
    }
}

void update() {
    int i;
    for (i = 0; i < 10; i++) {
        balls[i].x += balls[i].vx;
        balls[i].y += balls[i].vy;
        if (balls[i].x < 0 || balls[i].x > WORLD_WIDTH) {
            balls[i].vx = -balls[i].vx;
        }
        if (balls[i].y < 0 || balls[i].y > WORLD_HEIGHT) {
            balls[i].vy = -balls[i].vy;
        }
        if (balls[i].x == balls[i].vy) {
            balls[i].vy = -balls[i].vy;
        }
        if (balls[i].y == balls[i].vx) {
            balls[i].vx = -balls[i].vx;
        }
    }
}

void draw() {
    int i;
    for (i = 0; i < 10; i++) {
        printf("%.2f %.2f %+.2f %+.2f\n", balls[i].x, balls[i].y, balls[i].vx, balls[i].vy);
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        update();
        draw();
        sleep(0.01);
    }
    return 0;
}