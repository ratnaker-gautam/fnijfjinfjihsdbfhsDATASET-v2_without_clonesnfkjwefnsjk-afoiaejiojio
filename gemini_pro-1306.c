//GEMINI-pro DATASET v1.0 Category: Game ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600

typedef struct {
    double x, y;
    double dx, dy;
    double radius;
    int color;
} Ball;

Ball balls[100];
int numBalls = 0;

void addBall() {
    if (numBalls >= 100) return;
    Ball *ball = &balls[numBalls++];
    ball->x = rand() % WIDTH;
    ball->y = rand() % HEIGHT;
    ball->dx = (rand() % 2000 - 1000) / 1000.0;
    ball->dy = (rand() % 2000 - 1000) / 1000.0;
    ball->radius = rand() % 20 + 10;
    ball->color = rand() % 0xFFFFFF;
}

void update() {
    for (int i = 0; i < numBalls; i++) {
        Ball *ball = &balls[i];
        ball->x += ball->dx;
        ball->y += ball->dy;
        if (ball->x < 0 || ball->x > WIDTH) ball->dx *= -1;
        if (ball->y < 0 || ball->y > HEIGHT) ball->dy *= -1;
    }
}

void draw() {
    for (int i = 0; i < numBalls; i++) {
        Ball *ball = &balls[i];
        printf("<circle cx=\"%f\" cy=\"%f\" r=\"%f\" fill=\"#%06X\" />\n", ball->x, ball->y, ball->radius, ball->color);
    }
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 100; i++) addBall();
    while (1) {
        update();
        draw();
        usleep(10000);
    }
    return 0;
}