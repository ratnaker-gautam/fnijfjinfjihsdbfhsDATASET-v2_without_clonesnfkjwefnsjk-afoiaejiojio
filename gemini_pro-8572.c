//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1.0e6 // Timestep
#define NUM_BODIES 9 // Number of bodies

// Structure to store the properties of a body
typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

// Initialize the bodies
Body bodies[] = {
    {1.989e30, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0}, // Sun
    {3.302e23, 5.79e10, 0.0, 0.0, 0.0, 12.44e3, 0.0}, // Mercury
    {4.867e24, 1.082e11, 0.0, 0.0, 0.0, 35.02e3, 0.0}, // Venus
    {5.972e24, 1.496e11, 0.0, 0.0, 0.0, 30.30e3, 0.0}, // Earth
    {6.39e23, 2.279e11, 0.0, 0.0, 0.0, 24.01e3, 0.0}, // Mars
    {1.899e27, 7.785e11, 0.0, 0.0, 0.0, 13.07e3, 0.0}, // Jupiter
    {5.685e26, 1.433e12, 0.0, 0.0, 0.0, 9.69e3, 0.0}, // Saturn
    {8.683e25, 2.874e12, 0.0, 0.0, 0.0, 6.81e3, 0.0}, // Uranus
    {1.024e26, 4.504e12, 0.0, 0.0, 0.0, 5.43e3, 0.0}  // Neptune
};

// Calculate the gravitational force between two bodies
void calc_force(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double dz = body2->z - body1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * body1->mass * body2->mass / (r*r);

    body1->vx += f*dx/r * DT;
    body1->vy += f*dy/r * DT;
    body1->vz += f*dz/r * DT;

    body2->vx -= f*dx/r * DT;
    body2->vy -= f*dy/r * DT;
    body2->vz -= f*dz/r * DT;
}

// Update the positions and velocities of the bodies
void update_bodies() {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i+1; j < NUM_BODIES; j++) {
            calc_force(&bodies[i], &bodies[j]);
        }

        bodies[i].x += bodies[i].vx * DT;
        bodies[i].y += bodies[i].vy * DT;
        bodies[i].z += bodies[i].vz * DT;
    }
}

// Print the positions of the bodies to a file
void print_positions(char *filename) {
    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        perror("Error opening file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        fprintf(fp, "%lf %lf %lf\n", bodies[i].x, bodies[i].y, bodies[i].z);
    }

    fclose(fp);
}

// Main function
int main() {
    // Simulate the solar system for 1000 timesteps
    for (int i = 0; i < 1000; i++) {
        update_bodies();
    }

    // Print the positions of the bodies to a file
    print_positions("positions.txt");

    return 0;
}