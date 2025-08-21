//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#define WIDTH 80
#define HEIGHT 20
#define BALL_RADIUS 2
#define NUM_BALLS 10
typedef struct {
    double x, y, vx, vy;
} Ball;
Ball balls[NUM_BALLS];
void initBalls() {
    for (int i = 0; i < NUM_BALLS; i++) {
        balls[i].x = rand() % (WIDTH - 2 * BALL_RADIUS) + BALL_RADIUS;
        balls[i].y = rand() % (HEIGHT - 2 * BALL_RADIUS) + BALL_RADIUS;
        balls[i].vx = rand() % 5 - 2;
        balls[i].vy = rand() % 5 - 2;
    }
}
void printBalls() {
    for (int i = 0; i < NUM_BALLS; i++) {
        printf("(%lf, %lf) ", balls[i].x, balls[i].y);
    }
    printf("\n");
}
void updateBalls(double dt) {
    for (int i = 0; i < NUM_BALLS; i++) {
        double ax = 0, ay = 0;
        if (balls[i].x < BALL_RADIUS || balls[i].x > WIDTH - BALL_RADIUS) {
            ax = -2 * balls[i].vx;
        }
        if (balls[i].y < BALL_RADIUS || balls[i].y > HEIGHT - BALL_RADIUS) {
            ay = -2 * balls[i].vy;
            balls[i].y = HEIGHT - BALL_RADIUS;
            balls[i].vy *= -1;
        }
        balls[i].x += balls[i].vx * dt + 0.5 * ax * dt * dt;
        balls[i].y += balls[i].vy * dt + 0.5 * ay * dt * dt;
    }
}
void simulate(double timeStep) {
    srand(time(NULL));
    initBalls();
    double dt = 0.01;
    clock_t start = clock();
    double currentTime = 0.0;
    while (currentTime < timeStep) {
        updateBalls(dt);
        printBalls();
        currentTime += dt;
    }
    double elapsedTime = (double)(clock() - start) / CLOCKS_PER_SEC;
    printf("Simulation took %.2f seconds in real life.\n", elapsedTime);
}
int main() {
    simulate(10.0);
    return 0;
}