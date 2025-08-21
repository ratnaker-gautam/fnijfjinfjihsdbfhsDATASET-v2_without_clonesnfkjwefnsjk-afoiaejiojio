//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.674e-11

typedef struct {
    double x, y, z, m;
} body;

void init(body *planets, int n, double m_earth) {
    for (int i = 0; i < n; i++) {
        planets[i].m = m_earth;
        planets[i].x = rand() % 1000 - 500;
        planets[i].y = rand() % 1000 - 500;
        planets[i].z = rand() % 1000 - 500;
    }
}

void advance(body *planets, int n, double dt) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i!= j) {
                double r = sqrt(pow(planets[i].x - planets[j].x, 2) + pow(planets[i].y - planets[j].y, 2) + pow(planets[i].z - planets[j].z, 2));
                double f = G * planets[i].m * planets[j].m / pow(r, 2);
                planets[i].x += f * (planets[j].x - planets[i].x) / r * dt;
                planets[i].y += f * (planets[j].y - planets[i].y) / r * dt;
                planets[i].z += f * (planets[j].z - planets[i].z) / r * dt;
            }
        }
    }
}

void output(body *planets, int n) {
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i + 1, planets[i].x, planets[i].y, planets[i].z);
    }
}

int main() {
    srand(time(0));
    int n = 10;
    body planets[n];
    double m_earth = 5.972e24;
    init(planets, n, m_earth);
    double dt = 1e-3;
    int steps = 1000;
    for (int i = 0; i < steps; i++) {
        advance(planets, n, dt);
    }
    output(planets, n);
    return 0;
}