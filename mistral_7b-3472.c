//MISTRAL-7B DATASET v1.0 Category: Simulation of the Solar System ; Style: multivariable
#include <stdio.h>
#include <math.h>
#define NUM_PLANETS 5

typedef struct {
    double x, y;
    double dx, dy;
    double mass;
} Planet;

Planet solar_system[NUM_PLANETS] = {
    {0.0, 0.0, 1.0, 0.0, 5.97e24},
    {1.496e11, 0.0, 0, 29.78, 7.34e22},
    {-3.154e11, 0.0, 0, 174.8, 7.34e22},
    {-5.203e11, 0.0, 0, 171.0, 7.34e22},
    {-1.022e11, 1.047e12, 0, 356.0, 7.34e22}
};

void gravitational_force(Planet *planet1, Planet *planet2, double *force_x, double *force_y) {
    double G = 6.67430e-11;
    double distance = sqrt(pow(planet1->x - planet2->x, 2) + pow(planet1->y - planet2->y, 2));
    *force_x = (G * planet2->mass * (planet1->x - planet2->x)) / pow(distance, 3);
    *force_y = (G * planet2->mass * (planet1->y - planet2->y)) / pow(distance, 3);
}

void update_planet(Planet *planet) {
    double force_x = 0.0, force_y = 0.0;
    for (int i = 0; i < NUM_PLANETS; i++) {
        if (i != planet - solar_system) {
            gravitational_force(planet, &solar_system[i], &force_x, &force_y);
        }
    }
    planet->dx += force_x / planet->mass;
    planet->dy += force_y / planet->mass;
}

void simulate() {
    int steps = 100000;
    for (int i = 0; i < steps; i++) {
        for (int j = 0; j < NUM_PLANETS; j++) {
            update_planet(&solar_system[j]);
            printf("Planet %d: x=%.10f, y=%.10f\n", j + 1, solar_system[j].x, solar_system[j].y);
        }
    }
}

int main() {
    simulate();
    return 0;
}