//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000
#define GRAVITY 9.81
#define BOUNDARY 10

double x[SIZE];
double y[SIZE];
double vx[SIZE];
double vy[SIZE];
double ax[SIZE];
double ay[SIZE];

void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        x[i] = rand() % SIZE;
        y[i] = rand() % SIZE;
        vx[i] = (rand() % 10 - 5) * 0.1;
        vy[i] = (rand() % 10 - 5) * 0.1;
    }
}

void update() {
    for (int i = 0; i < SIZE; i++) {
        ax[i] = 0;
        ay[i] = GRAVITY;

        if (x[i] >= BOUNDARY) {
            ax[i] = -0.1;
        } else if (x[i] <= 0) {
            ax[i] = 0.1;
        }

        if (y[i] >= BOUNDARY) {
            ay[i] = -0.1;
        } else if (y[i] <= 0) {
            ay[i] = 0.1;
        }

        x[i] += vx[i];
        y[i] += vy[i];

        vx[i] += ax[i];
        vy[i] += ay[i];
    }
}

void draw() {
    for (int i = 0; i < SIZE; i++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    init();

    while (1) {
        update();
        draw();
        usleep(100000);
    }

    return 0;
}