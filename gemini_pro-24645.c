//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant
#define M_SUN 1.989e30 // Mass of the Sun
#define DT 1          // Time step in days

typedef struct {
    double m;       // Mass in kg
    double x, y, z; // Position in m
    double vx, vy, vz; // Velocity in m/s
} Body;

// Initialize the solar system
Body sun = {M_SUN, 0, 0, 0, 0, 0, 0};
Body earth = {5.972e24, 1.496e11, 0, 0, 0, 30000, 0};
Body mars = {6.417e23, 2.279e11, 0, 0, 0, 24000, 0};
Body jupiter = {1.899e27, 7.785e11, 0, 0, 0, 13000, 0};
Body saturn = {5.685e26, 1.434e12, 0, 0, 0, 9000, 0};
Body uranus = {8.683e25, 2.871e12, 0, 0, 0, 6800, 0};
Body neptune = {1.024e26, 4.504e12, 0, 0, 0, 5400, 0};

// Calculate the gravitational force between two bodies
void calc_force(Body *b1, Body *b2) {
    double dx = b2->x - b1->x;
    double dy = b2->y - b1->y;
    double dz = b2->z - b1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);
    double f = G * b1->m * b2->m / (r * r);

    b1->vx += f * dx / r * DT / b1->m;
    b1->vy += f * dy / r * DT / b1->m;
    b1->vz += f * dz / r * DT / b1->m;

    b2->vx -= f * dx / r * DT / b2->m;
    b2->vy -= f * dy / r * DT / b2->m;
    b2->vz -= f * dz / r * DT / b2->m;
}

// Update the positions and velocities of the bodies
void update(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            calc_force(&bodies[i], &bodies[j]);
        }

        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
        bodies[i].z += bodies[i].vz * DT;
    }
}

// Print the positions of the bodies
void print_positions(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    // Number of time steps
    int num_steps = 10000;

    // Initialize the array of bodies
    Body bodies[] = {sun, earth, mars, jupiter, saturn, uranus, neptune};
    int num_bodies = sizeof(bodies) / sizeof(Body);

    // Run the simulation
    for (int i = 0; i < num_steps; i++) {
        update(bodies, num_bodies);
    }

    // Print the final positions of the bodies
    print_positions(bodies, num_bodies);

    return 0;
}