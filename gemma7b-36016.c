//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PLANETS 10

typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Planet;

void calculate_gravity(Planet *planet1, Planet *planet2) {
    double mass_product = planet1->mass * planet2->mass;
    double distance_square = (planet2->x - planet1->x) * (planet2->x - planet1->x) + (planet2->y - planet1->y) * (planet2->y - planet1->y) + (planet2->z - planet1->z) * (planet2->z - planet1->z);
    double gravity_force = mass_product / distance_square;
    planet1->vx += gravity_force * (planet2->x - planet1->x) / planet1->mass;
    planet1->vy += gravity_force * (planet2->y - planet1->y) / planet1->mass;
    planet1->vz += gravity_force * (planet2->z - planet1->z) / planet1->mass;
}

int main() {
    Planet planets[MAX_PLANETS];

    // Initialize the planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].mass = rand() % 1000;
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].z = rand() % 1000;
        planets[i].vx = rand() % 1000;
        planets[i].vy = rand() % 1000;
        planets[i].vz = rand() % 1000;
    }

    // Calculate the gravity between each pair of planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        for (int j = i; j < MAX_PLANETS; j++) {
            if (i != j) {
                calculate_gravity(&planets[i], &planets[j]);
            }
        }
    }

    // Print the final positions and velocities of the planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("%s: (%f, %f, %f) - (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z, planets[i].vx, planets[i].vy, planets[i].vz);
    }

    return 0;
}