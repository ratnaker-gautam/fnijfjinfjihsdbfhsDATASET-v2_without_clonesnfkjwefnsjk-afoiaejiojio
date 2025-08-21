//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159
#define G 6.67e-11
#define STEP 0.01
#define SIZE 100

double x[SIZE], y[SIZE], vx[SIZE], vy[SIZE], ax[SIZE], ay[SIZE], m[SIZE];
double dt = STEP;
int n = 0;

// Initialize particles
void init() {
    srand(time(NULL));
    for (int i = 0; i < SIZE; i++) {
        x[i] = rand() % 100;
        y[i] = rand() % 100;
        vx[i] = (rand() % 200 - 100) / 100.0;
        vy[i] = (rand() % 200 - 100) / 100.0;
        m[i] = rand() % 10 + 1;
    }
}

// Calculate forces
void forces() {
    for (int i = 0; i < SIZE; i++) {
        for (int j = i + 1; j < SIZE; j++) {
            double dx = x[j] - x[i];
            double dy = y[j] - y[i];
            double r = sqrt(dx * dx + dy * dy);
            if (r > 0) {
                double f = G * m[i] * m[j] / (r * r);
                ax[i] -= dx * f;
                ay[i] -= dy * f;
                ax[j] += dx * f;
                ay[j] += dy * f;
            }
        }
    }
}

// Update positions
void update() {
    for (int i = 0; i < SIZE; i++) {
        x[i] += vx[i] * dt;
        y[i] += vy[i] * dt;
    }
}

// Draw particles
void draw() {
    for (int i = 0; i < SIZE; i++) {
        int x1 = (int) x[i];
        int y1 = (int) y[i];
        printf("*");
    }
    printf("\n");
}

// Main loop
int main() {
    init();
    while (1) {
        forces();
        update();
        draw();
        usleep(100000);
    }
    return 0;
}