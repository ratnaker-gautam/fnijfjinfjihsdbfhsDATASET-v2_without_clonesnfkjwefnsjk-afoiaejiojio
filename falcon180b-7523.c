//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define SIZE 1000
#define GRAVITY 9.81
#define DAMPING 0.5
#define DELTA_T 0.01

double x[SIZE], vx[SIZE], y[SIZE], vy[SIZE], m[SIZE], k[SIZE];
double dt, t = 0, tf = 10;
int i, n;

void init() {
    srand(time(NULL));
    for (i = 0; i < SIZE; i++) {
        x[i] = rand() % 100;
        y[i] = rand() % 100;
        vx[i] = 0;
        vy[i] = 0;
        m[i] = rand() % 10 + 1;
        k[i] = rand() % 10 + 1;
    }
}

void update() {
    for (i = 0; i < SIZE; i++) {
        x[i] += vx[i] * DELTA_T;
        y[i] += vy[i] * DELTA_T;
        vx[i] += GRAVITY * DELTA_T;
        vy[i] += GRAVITY * DELTA_T;
        vx[i] -= DAMPING * m[i] * DELTA_T;
        vy[i] -= DAMPING * k[i] * DELTA_T;
    }
}

void print() {
    for (i = 0; i < SIZE; i++) {
        printf("%.2f %.2f\n", x[i], y[i]);
    }
}

int main() {
    init();
    while (t < tf) {
        update();
        print();
        t += DELTA_T;
    }
    return 0;
}