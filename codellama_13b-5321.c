//Code Llama-13B DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
// planet_gravity.c
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // gravitational constant
#define PI 3.14159

struct planet {
    double mass;
    double radius;
    double x, y, z;
};

void compute_gravity(struct planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double dz = planets[i].z - planets[j].z;
            double dist = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * planets[i].mass * planets[j].mass / dist;
            double x_force = force * dx / dist;
            double y_force = force * dy / dist;
            double z_force = force * dz / dist;
            planets[i].x += x_force;
            planets[i].y += y_force;
            planets[i].z += z_force;
            planets[j].x -= x_force;
            planets[j].y -= y_force;
            planets[j].z -= z_force;
        }
    }
}

int main() {
    int num_planets = 5;
    struct planet planets[num_planets];

    // initialize planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].mass = i + 1;
        planets[i].radius = i + 1;
        planets[i].x = 0;
        planets[i].y = 0;
        planets[i].z = 0;
    }

    // simulate planetary motion
    for (int i = 0; i < 100000; i++) {
        compute_gravity(planets, num_planets);
    }

    // print final positions
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%f, %f, %f)\n", i, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}