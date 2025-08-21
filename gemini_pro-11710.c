//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Some basic types and constants
typedef struct {
    double x, y, z;
} vec3d;

typedef struct {
    vec3d pos;
    vec3d vel;
    double mass;
} body;

#define G 6.67e-11 // Gravitational constant
#define DT 1.0e-4 // Time step

// The main function
int main(void) {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of bodies
    body bodies[100];

    // Initialize the bodies with random positions and velocities
    for (int i = 0; i < 100; i++) {
        bodies[i].pos.x = (double)rand() / RAND_MAX * 10000.0;
        bodies[i].pos.y = (double)rand() / RAND_MAX * 10000.0;
        bodies[i].pos.z = (double)rand() / RAND_MAX * 10000.0;
        bodies[i].vel.x = (double)rand() / RAND_MAX * 10.0;
        bodies[i].vel.y = (double)rand() / RAND_MAX * 10.0;
        bodies[i].vel.z = (double)rand() / RAND_MAX * 10.0;
        bodies[i].mass = (double)rand() / RAND_MAX * 1000.0;
    }

    // Run the simulation for 100 time steps
    for (int t = 0; t < 100; t++) {
        // Update the forces on each body
        for (int i = 0; i < 100; i++) {
            bodies[i].vel.x = 0.0;
            bodies[i].vel.y = 0.0;
            bodies[i].vel.z = 0.0;
            for (int j = 0; j < 100; j++) {
                if (i != j) {
                    double dx = bodies[i].pos.x - bodies[j].pos.x;
                    double dy = bodies[i].pos.y - bodies[j].pos.y;
                    double dz = bodies[i].pos.z - bodies[j].pos.z;
                    double r = sqrt(dx * dx + dy * dy + dz * dz);
                    double f = G * bodies[i].mass * bodies[j].mass / (r * r);
                    bodies[i].vel.x += f * dx / r;
                    bodies[i].vel.y += f * dy / r;
                    bodies[i].vel.z += f * dz / r;
                }
            }
        }

        // Update the positions of each body
        for (int i = 0; i < 100; i++) {
            bodies[i].pos.x += bodies[i].vel.x * DT;
            bodies[i].pos.y += bodies[i].vel.y * DT;
            bodies[i].pos.z += bodies[i].vel.z * DT;
        }
    }

    // Print the final positions of the bodies
    for (int i = 0; i < 100; i++) {
        printf("Body %d: (%f, %f, %f)\n", i, bodies[i].pos.x, bodies[i].pos.y, bodies[i].pos.z);
    }

    return 0;
}