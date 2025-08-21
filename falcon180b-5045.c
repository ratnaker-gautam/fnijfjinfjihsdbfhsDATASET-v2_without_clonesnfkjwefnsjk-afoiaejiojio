//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674 * pow(10, -11) // Gravitational constant in Nm^2/kg^2
#define PI 3.14159265358979323846

struct planet {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
};

void initPlanets(struct planet *p, int n) {
    srand(time(NULL));
    for (int i = 0; i < n; i++) {
        p[i].x = rand() % 1000 - 500;
        p[i].y = rand() % 1000 - 500;
        p[i].z = rand() % 1000 - 500;
        p[i].vx = rand() % 10 - 5;
        p[i].vy = rand() % 10 - 5;
        p[i].vz = rand() % 10 - 5;
        p[i].m = rand() % 100 + 1;
    }
}

void calcForces(struct planet *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            double dx = p[j].x - p[i].x;
            double dy = p[j].y - p[i].y;
            double dz = p[j].z - p[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double F = G * p[i].m * p[j].m / (r * r);
            p[i].ax += dx * F;
            p[i].ay += dy * F;
            p[i].az += dz * F;
            p[j].ax -= dx * F;
            p[j].ay -= dy * F;
            p[j].az -= dz * F;
        }
    }
}

void updatePositions(struct planet *p, double dt, int n) {
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * dt;
        p[i].y += p[i].vy * dt;
        p[i].z += p[i].vz * dt;
        p[i].vx += p[i].ax * dt;
        p[i].vy += p[i].ay * dt;
        p[i].vz += p[i].az * dt;
    }
}

void printPlanets(struct planet *p, int n) {
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%f, %f, %f) Mass: %d\n", i + 1, p[i].x, p[i].y, p[i].z, p[i].m);
    }
}

int main() {
    int n = 10;
    struct planet p[n];
    initPlanets(p, n);
    double dt = 0.01;
    int steps = 100;
    for (int i = 0; i < steps; i++) {
        calcForces(p, n);
        updatePositions(p, dt, n);
    }
    printPlanets(p, n);
    return 0;
}