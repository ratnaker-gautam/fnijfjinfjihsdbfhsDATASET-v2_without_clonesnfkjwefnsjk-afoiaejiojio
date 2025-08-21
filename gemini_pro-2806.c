//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: brave
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11        // Gravitational constant
#define M_SUN 1.989e30     // Mass of the sun in kg
#define M_EARTH 5.972e24   // Mass of the Earth in kg
#define RADIUS_SUN 6.955e8  // Radius of the sun in m
#define RADIUS_EARTH 6.371e6 // Radius of the Earth in m

typedef struct {
    double x;
    double y;
    double z;
    double mass;
} Body;

Body bodies[] = {
    {0, 0, 0, M_SUN},  // Sun
    {0, 1.5e11, 0, M_EARTH}, // Earth
};

int main() {
    int num_bodies = sizeof(bodies) / sizeof(bodies[0]);

    double dt = 3600;  // Time step in seconds
    double t = 0;    // Current time

    while (1) {
        // Calculate the forces on each body
        for (int i = 0; i < num_bodies; i++) {
            for (int j = i + 1; j < num_bodies; j++) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double f = G * bodies[i].mass * bodies[j].mass / (r * r);
                double ax = f * dx / r;
                double ay = f * dy / r;
                double az = f * dz / r;
                bodies[i].x += ax * dt;
                bodies[i].y += ay * dt;
                bodies[i].z += az * dt;
                bodies[j].x -= ax * dt;
                bodies[j].y -= ay * dt;
                bodies[j].z -= az * dt;
            }
        }

        // Update the time
        t += dt;

        // Print the positions of the bodies
        printf("t = %.2f s\n", t);
        for (int i = 0; i < num_bodies; i++) {
            printf("Body %d: (%.2e, %.2e, %.2e)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
        }
        printf("\n");
    }

    return 0;
}