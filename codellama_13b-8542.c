//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
/*
 * A Linus Torvalds-style C planet gravity simulation program
 */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11
#define PI 3.14159

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double mass;
} Planet;

void simulate_planet_gravity(Planet *planet, Planet *other_planet, double time_step) {
    double distance = sqrt(pow(planet->x - other_planet->x, 2) + pow(planet->y - other_planet->y, 2) + pow(planet->z - other_planet->z, 2));
    double force = G * planet->mass * other_planet->mass / pow(distance, 3);
    double angle = atan2(other_planet->y - planet->y, other_planet->x - planet->x);
    planet->vx += force * cos(angle) * time_step;
    planet->vy += force * sin(angle) * time_step;
    planet->vz += force * sin(angle) * time_step;
}

int main() {
    Planet planets[3];
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].mass = 10000;
    planets[1].x = 10;
    planets[1].y = 0;
    planets[1].z = 0;
    planets[1].mass = 10000;
    planets[2].x = 0;
    planets[2].y = 10;
    planets[2].z = 0;
    planets[2].mass = 10000;

    double time_step = 0.01;
    for (int i = 0; i < 10000; i++) {
        for (int j = 0; j < 3; j++) {
            simulate_planet_gravity(&planets[j], &planets[0], time_step);
        }
    }

    printf("Planet 0: %f %f %f\n", planets[0].x, planets[0].y, planets[0].z);
    printf("Planet 1: %f %f %f\n", planets[1].x, planets[1].y, planets[1].z);
    printf("Planet 2: %f %f %f\n", planets[2].x, planets[2].y, planets[2].z);

    return 0;
}