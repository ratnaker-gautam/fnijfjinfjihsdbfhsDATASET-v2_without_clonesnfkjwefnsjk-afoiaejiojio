//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: secure
#include <stdio.h>
#include <stdlib.h>

#define MAX_PLANETS 100

typedef struct Planet {
    char name[20];
    int mass;
    double x, y, z;
    double vx, vy, vz;
    double acceleration_x, acceleration_y, acceleration_z;
} Planet;

void calculate_gravity(Planet *planet) {
    double total_mass = 0;
    for (int i = 0; i < MAX_PLANETS; i++) {
        if (planet != &planet[i]) {
            total_mass += planet[i].mass;
        }
    }

    planet->acceleration_x = (total_mass * planet->vx) / planet->mass;
    planet->acceleration_y = (total_mass * planet->vy) / planet->mass;
    planet->acceleration_z = (total_mass * planet->vz) / planet->mass;
}

int main() {
    Planet planets[MAX_PLANETS];

    // Create and initialize planets
    for (int i = 0; i < MAX_PLANETS; i++) {
        planets[i].name[0] = '\0';
        planets[i].mass = 0;
        planets[i].x = 0.0;
        planets[i].y = 0.0;
        planets[i].z = 0.0;
        planets[i].vx = 0.0;
        planets[i].vy = 0.0;
        planets[i].vz = 0.0;
        planets[i].acceleration_x = 0.0;
        planets[i].acceleration_y = 0.0;
        planets[i].acceleration_z = 0.0;
    }

    // Calculate gravity for each planet
    for (int i = 0; i < MAX_PLANETS; i++) {
        calculate_gravity(&planets[i]);
    }

    // Print results
    for (int i = 0; i < MAX_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Mass: %d\n", planets[i].mass);
        printf("Acceleration: (%f, %f, %f)\n", planets[i].acceleration_x, planets[i].acceleration_y, planets[i].acceleration_z);
        printf("\n");
    }

    return 0;
}