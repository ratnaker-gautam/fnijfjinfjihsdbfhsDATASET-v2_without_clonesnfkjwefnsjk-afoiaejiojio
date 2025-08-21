//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000

double x[N], y[N], vx[N], vy[N];
int i, j;
double dt = 0.01, t = 0.0;
double m = 1.0;
double k = 0.1;
double r = 0.5;

void init() {
    for (i = 0; i < N; i++) {
        x[i] = rand() % 800 - 400;
        y[i] = rand() % 600 - 300;
        vx[i] = (rand() % 10 - 5) * 0.1;
        vy[i] = (rand() % 10 - 5) * 0.1;
    }
}

void draw() {
    system("clear");
    for (i = 0; i < N; i++) {
        printf("@%d,%d\n", x[i], y[i]);
    }
    printf("\n");
    fflush(stdout);
}

void forces() {
    for (i = 0; i < N; i++) {
        for (j = 0; j < N; j++) {
            if (sqrt(pow(x[i] - x[j], 2) + pow(y[i] - y[j], 2)) < r) {
                double dx = x[j] - x[i];
                double dy = y[j] - y[i];
                double dist = sqrt(pow(dx, 2) + pow(dy, 2));
                double force = k * m * pow(dist - r, 2) / pow(dist, 3);
                vx[i] -= dx * force / dist;
                vy[i] -= dy * force / dist;
            }
        }
    }
}

void update() {
    for (i = 0; i < N; i++) {
        x[i] += vx[i] * dt;
        y[i] += vy[i] * dt;
        if (x[i] < 0) {
            x[i] = 800 - x[i];
        } else if (x[i] > 800) {
            x[i] = x[i] - 800;
        }
        if (y[i] < 0) {
            y[i] = 600 - y[i];
        } else if (y[i] > 600) {
            y[i] = y[i] - 600;
        }
    }
}

int main() {
    srand(time(NULL));
    init();
    while (1) {
        draw();
        forces();
        update();
        usleep(16667);
    }
    return 0;
}