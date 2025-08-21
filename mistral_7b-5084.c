//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 80
#define HEIGHT 20
#define RADIUS 2

typedef struct {
    int x, y;
    double vx, vy;
} Ball;

Ball balls[10];
int numBalls = 0;

void initBalls() {
    for (int i = 0; i < WIDTH * HEIGHT; i++) {
        if (numBalls >= 10) break;
        balls[numBalls].x = rand() % WIDTH;
        balls[numBalls].y = rand() % HEIGHT;
        balls[numBalls].vx = (double) (rand() % 5) / 10.0;
        balls[numBalls].vy = (double) (rand() % 5) / 10.0;
        numBalls++;
    }
}

void updateBalls() {
    for (int i = 0; i < numBalls; i++) {
        balls[i].x += balls[i].vx;
        balls[i].y += balls[i].vy;

        // Check walls collision
        if (balls[i].x < 0 || balls[i].x >= WIDTH) {
            balls[i].vx = -balls[i].vx;
        }

        if (balls[i].y < 0) {
            balls[i].vy = -balls[i].vy;
            balls[i].x += balls[i].vx;
        }

        if (balls[i].y >= HEIGHT) {
            for (int j = 0; j < numBalls; j++) {
                if (&balls[i] != &balls[j] && sqrt(pow(balls[i].x - balls[j].x, 2) + pow(balls[i].y - balls[j].y, 2)) <= 2 * RADIUS) {
                    balls[i].vx = -balls[i].vx;
                    balls[i].vy = -balls[i].vy;
                    balls[j].vx = -balls[j].vx;
                    balls[j].vy = -balls[j].vy;
                    break;
                }
            }
        }
    }
}

void printScreen() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int hit = 0;
            for (int i = 0; i < numBalls; i++) {
                if (x == balls[i].x && y == balls[i].y) {
                    hit = 1;
                    break;
                }
            }
            if (hit) printf("#");
            else printf(" ");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    initBalls();

    int running = 1;
    while (running) {
        updateBalls();
        printScreen();
        fflush(stdout);
        usleep(10000);

        for (int i = 0; i < numBalls; i++) {
            if (balls[i].x < 0 || balls[i].x >= WIDTH || balls[i].y < 0 || balls[i].y >= HEIGHT) {
                running = 0;
                break;
            }
        }
    }

    printf("Suddenly, a black hole appeared on the screen and swallowed all the balls!\n");
    return 0;
}