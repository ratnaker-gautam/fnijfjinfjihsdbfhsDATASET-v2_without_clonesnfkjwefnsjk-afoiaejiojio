//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define SIZE 1000
#define GRAVITY 9.81
#define DAMPING 0.1
#define TIME_STEP 0.001

double x[SIZE], y[SIZE], vx[SIZE], vy[SIZE];
double m, r;

void init() {
    srand(time(NULL));
    m = 1.0;
    r = 0.5;
    for (int i = 0; i < SIZE; i++) {
        x[i] = rand() % 1000;
        y[i] = rand() % 1000;
        vx[i] = (rand() % 1000) - 500;
        vy[i] = (rand() % 1000) - 500;
    }
}

void update() {
    for (int i = 0; i < SIZE; i++) {
        x[i] += vx[i] * TIME_STEP;
        y[i] += vy[i] * TIME_STEP;
        vx[i] += GRAVITY * TIME_STEP;
        vy[i] += 0.0 * TIME_STEP;
        if (x[i] > 1000) {
            x[i] = 1000;
            vx[i] = -vx[i];
        } else if (x[i] < 0) {
            x[i] = 0;
            vx[i] = -vx[i];
        }
        if (y[i] > 1000) {
            y[i] = 1000;
            vy[i] = -vy[i];
        } else if (y[i] < 0) {
            y[i] = 0;
            vy[i] = -vy[i];
        }
    }
}

void draw() {
    for (int i = 0; i < SIZE; i++) {
        printf("%.2f %.2f\n", x[i], y[i]);
    }
}

int main() {
    init();
    for (int i = 0; i < 100; i++) {
        update();
        draw();
    }
    return 0;
}