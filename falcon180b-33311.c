//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} particle;

void init(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        p[i].x = rand() % 1000 - 500;
        p[i].y = rand() % 1000 - 500;
        p[i].z = rand() % 1000 - 500;
        p[i].vx = 0;
        p[i].vy = 0;
        p[i].vz = 0;
        p[i].mass = 1;
    }
}

void force(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i!= j) {
                double dx = p[j].x - p[i].x;
                double dy = p[j].y - p[i].y;
                double dz = p[j].z - p[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double f = G * p[i].mass * p[j].mass / (r*r);
                p[i].vx += dx * f;
                p[i].vy += dy * f;
                p[i].vz += dz * f;
            }
        }
    }
}

void update(particle *p, int n, double dt) {
    for (int i = 0; i < n; i++) {
        p[i].x += p[i].vx * dt;
        p[i].y += p[i].vy * dt;
        p[i].z += p[i].vz * dt;
    }
}

void print(particle *p, int n) {
    for (int i = 0; i < n; i++) {
        printf("(%f,%f,%f)\n", p[i].x, p[i].y, p[i].z);
    }
}

int main() {
    int n = 100;
    particle p[n];
    init(p, n);
    for (int i = 0; i < 1000; i++) {
        force(p, n);
        update(p, n, 0.01);
    }
    print(p, n);
    return 0;
}