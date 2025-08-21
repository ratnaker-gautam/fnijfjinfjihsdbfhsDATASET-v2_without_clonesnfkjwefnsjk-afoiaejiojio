//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 1000 // Number of particles
#define G 6.674*pow(10,-11) // Gravitational constant
#define PI 3.14159265358979323846 // Pi
#define dt 0.001 // Time step

double x[N], y[N], vx[N], vy[N], ax[N], ay[N], fx[N], fy[N]; // Particle properties
double m[N]; // Masses of particles
double r[N]; // Radii of particles

void init() {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        x[i] = rand() % 1000;
        y[i] = rand() % 1000;
        vx[i] = rand() % 10 - 5;
        vy[i] = rand() % 10 - 5;
        ax[i] = 0;
        ay[i] = 0;
        m[i] = rand() % 1000;
        r[i] = sqrt(pow(x[i], 2) + pow(y[i], 2));
    }
}

void forces() {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i!= j) {
                double dx = x[j] - x[i];
                double dy = y[j] - y[i];
                double r2 = pow(dx, 2) + pow(dy, 2);
                if (r2 > 0 && r2 < pow(r[i] + r[j], 2)) {
                    double f = G * m[i] * m[j] / pow(r2, 1.5);
                    fx[i] -= dx * f;
                    fy[i] -= dy * f;
                    fx[j] += dx * f;
                    fy[j] += dy * f;
                }
            }
        }
    }
}

void update() {
    for (int i = 0; i < N; i++) {
        ax[i] += fx[i] / m[i];
        ay[i] += fy[i] / m[i];
        vx[i] += ax[i] * dt;
        vy[i] += ay[i] * dt;
        x[i] += vx[i] * dt;
        y[i] += vy[i] * dt;
    }
}

void print() {
    for (int i = 0; i < N; i++) {
        printf("Particel %d: (%d, %d) Mass: %d Radius: %d\n", i, x[i], y[i], m[i], r[i]);
    }
}

int main() {
    init();
    while (1) {
        forces();
        update();
        print();
        system("clear");
    }
    return 0;
}