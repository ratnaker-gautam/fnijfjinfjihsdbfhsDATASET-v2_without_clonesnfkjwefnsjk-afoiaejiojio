//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITY 9.80665

// Define a structure for a planet
typedef struct Planet {
    char name[20];
    double mass;
    double x;
    double y;
    double z;
    double velocity_x;
    double velocity_y;
    double velocity_z;
} Planet;

int main() {
    // Create an array of planets
    Planet planets[5] = {
        {"Aegna", 1e24, 0.0, 0.0, 0.0, -2.0, 1.0, 0.0},
        {"Olympus", 1e22, 1.0, 0.0, 0.0, 0.0, -1.0, 0.0},
        {"Zenith", 1e20, 0.0, 1.0, 0.0, 0.0, 0.0, 1.0},
        {"Asgard", 1e23, 0.0, 0.0, 1.0, 1.0, 0.0, 0.0},
        {"Nirvana", 1e21, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0}
    };

    // Calculate the gravitational force between each pair of planets
    for (int i = 0; i < 5; i++) {
        for (int j = 0; j < 5; j++) {
            if (i != j) {
                double distance = sqrt(pow(planets[i].x - planets[j].x, 2) + pow(planets[i].y - planets[j].y, 2) + pow(planets[i].z - planets[j].z, 2));
                double force = GRAVITY * planets[i].mass * planets[j].mass / distance;
                planets[i].velocity_x += force * (planets[j].x - planets[i].x) / planets[i].mass;
                planets[i].velocity_y += force * (planets[j].y - planets[i].y) / planets[i].mass;
                planets[i].velocity_z += force * (planets[j].z - planets[i].z) / planets[i].mass;
            }
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < 5; i++) {
        planets[i].x += planets[i].velocity_x * 0.01;
        planets[i].y += planets[i].velocity_y * 0.01;
        planets[i].z += planets[i].velocity_z * 0.01;
    }

    // Print the positions of the planets
    for (int i = 0; i < 5; i++) {
        printf("%s is at (%f, %f, %f)\n", planets[i].name, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}