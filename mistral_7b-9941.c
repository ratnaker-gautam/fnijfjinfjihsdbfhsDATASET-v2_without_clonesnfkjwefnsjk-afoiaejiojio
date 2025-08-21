//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define PI 3.14159265358979323846

typedef struct {
    double x, y;
    double mass, ax, ay;
} Body;

void gravitate(Body *a, Body *b, double G) {
    double dx = a->x - b->x;
    double dy = a->y - b->y;
    double rsq = sqrt(dx * dx + dy * dy);
    double f = G * b->mass / rsq;

    a->ax -= f * dx / rsq;
    a->ay -= f * dy / rsq;
    b->ax += f * dx / rsq;
    b->ay += f * dy / rsq;
}

void update(Body *planets, int num_planets, double dt, double G) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            gravitate(&planets[i], &planets[j], G);
        }

        planets[i].x += planets[i].ax * dt;
        planets[i].y += planets[i].ay * dt;
    }
}

void print(Body *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("\nPlanet %d:\n", i + 1);
        printf("Position: (%lf, %lf)\n", planets[i].x, planets[i].y);
        printf("Velocity: (%lf, %lf)\n", planets[i].ax, planets[i].ay);
        printf("Mass: %lf\n", planets[i].mass);
    }
}

int main() {
    srand(time(NULL));

    double G = 6.67430e-11; // gravitational constant
    double dt = 86400; // one day

    Body Mercury = {2.97e23, 0, 0, 5.79e24, 0, 4.6e-3}; // initial conditions
    Body Venus = {4.602e24, 0, 0, 4.65e24, 0, 1.08e-3};
    Body Earth = {5.97e24, 0, 0, 5.97e24, 0, 0};
    Body Mars = {6.39e23, 0, 0, 6.41e24, 0, 3.52e-3};
    Body Jupiter = {1.898e27, 7.78e22, 1.267e22, 1.898e27, 0, 1.267e22};

    Body planets[5] = {Mercury, Venus, Earth, Mars, Jupiter};

    int num_planets = 5;

    for (int i = 0; i < 100; i++) {
        update(planets, num_planets, dt, G);
    }

    print(planets, num_planets);

    return 0;
}