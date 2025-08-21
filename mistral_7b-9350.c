//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <math.h>
#define PI M_PI

typedef struct {
    double x, y, vx, vy, mass;
} Body;

double G = 6.6743e-11; // gravitational constant

void update_velocities(Body *planet, Body *sun, double dt) {
    double dx = planet->x - sun->x, dy = planet->y - sun->y;
    double r = sqrt(dx * dx + dy * dy);

    planet->vx -= G * sun->mass * dx / (r * r * r);
    planet->vy -= G * sun->mass * dy / (r * r * r);
}

void update_positions(Body *planet, Body *sun, double dt) {
    planet->x += planet->vx * dt;
    planet->y += planet->vy * dt;
    update_velocities(planet, sun, dt);
}

void print_positions(const char *name, Body planet) {
    printf("%s:\n", name);
    printf("x: %.2f\n", planet.x);
    printf("y: %.2f\n", planet.y);
    printf("vx: %.2f\n", planet.vx);
    printf("vy: %.2f\n\n", planet.vy);
}

int main() {
    Body sun = {0, 0, 0, 0, 1.989e30};
    Body mercury = {5.79e10, 2.22e11, 2.20e4, 1.20e4, 5.79e24};
    Body venus = {1.08e11, 3.55e11, 1.08e4, 7.23e3, 4.67e24};
    Body earth = {1.496e11, 0, 0, 2.98e3, 5.97e24};
    Body mars = {3.38e11, 1.52e12, 2.41e3, 3.77e3, 6.39e23};

    double dt = 86400; // one day in seconds

    for (int i = 0; i < 365; i++) {
        update_positions(&earth, &sun, dt);
        update_positions(&mars, &sun, dt);
        update_positions(&venus, &sun, dt);
        update_positions(&mercury, &sun, dt);

        print_positions("Sun", sun);
        print_positions("Mercury", mercury);
        print_positions("Venus", venus);
        print_positions("Earth", earth);
        print_positions("Mars", mars);
        printf("\n");
    }

    return 0;
}