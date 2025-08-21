//MISTRAL-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI M_PI

typedef struct {
    double x, y, mass, vx, vy;
} Planet;

void gravitational_force(Planet *p1, Planet *p2, double G) {
    double r = sqrt(pow(p1->x - p2->x, 2) + pow(p1->y - p2->y, 2));
    double F = G * p1->mass * p2->mass / (pow(r, 2));

    p1->vx -= F * (p2->x - p1->x) / r;
    p1->vy -= F * (p2->y - p1->y) / r;
    p2->vx += F * (p1->x - p2->x) / r;
    p2->vy += F * (p1->y - p2->y) / r;
}

void update_position(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

int main() {
    Planet sun = {0, 0, 1e30, 0, 0};
    Planet mercury = {5.79e10, 0, 5.71e24, 2.2029e4, 0};
    Planet venus = {1.08e11, 0, 4.67e24, 3.5696e4, 0};
    Planet earth = {1.496e11, 0, 5.97e24, 2.9783e4, 0};
    double G = 6.67300e-11;
    double h, dt = 86400; // seconds in a day

    for (int i = 0; i < 1e5; i++) {
        gravitational_force(&mercury, &sun, G);
        gravitational_force(&venus, &sun, G);
        gravitational_force(&earth, &sun, G);
        gravitational_force(&mercury, &venus, G);
        gravitational_force(&mercury, &earth, G);
        gravitational_force(&venus, &earth, G);

        update_position(&mercury, dt);
        update_position(&venus, dt);
        update_position(&earth, dt);

        h = sqrt(pow(mercury.x - sun.x, 2) + pow(mercury.y - sun.y, 2));
        printf("Mercury-Sun distance: %.2f km\n", h);
    }

    return 0;
}