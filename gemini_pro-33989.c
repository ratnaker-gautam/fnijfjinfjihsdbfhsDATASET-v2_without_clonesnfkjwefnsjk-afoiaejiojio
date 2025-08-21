//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define EARTH_MASS 5.972e24

// Define the radius of the Earth
#define EARTH_RADIUS 6.371e6

// Define the time step
#define DT 100

// Define the number of particles
#define N 100

// Define the particle structure
typedef struct {
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
    double m;
} particle;

// Initialize the particles
void initialize_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Generate a random position within a sphere of radius 100000 m
        p[i].x = 100000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
        p[i].y = 100000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
        p[i].z = 100000 * (2 * ((double)rand() / (double)RAND_MAX) - 1);

        // Generate a random velocity within a range of -100 m/s to 100 m/s
        p[i].vx = 200 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
        p[i].vy = 200 * (2 * ((double)rand() / (double)RAND_MAX) - 1);
        p[i].vz = 200 * (2 * ((double)rand() / (double)RAND_MAX) - 1);

        // Set the mass of the particle to 1 kg
        p[i].m = 1;
    }
}

// Calculate the gravitational force between two particles
void calculate_gravitational_force(particle *p1, particle *p2, double *fx, double *fy, double *fz) {
    // Calculate the distance between the two particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    *fx = G * p1->m * p2->m * dx / (r * r * r);
    *fy = G * p1->m * p2->m * dy / (r * r * r);
    *fz = G * p1->m * p2->m * dz / (r * r * r);
}

// Update the positions and velocities of the particles
void update_particles(particle *p) {
    // Calculate the gravitational force between each pair of particles
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double fx, fy, fz;
            calculate_gravitational_force(&p[i], &p[j], &fx, &fy, &fz);

            // Update the accelerations of the particles
            p[i].vx += fx / p[i].m * DT;
            p[i].vy += fy / p[i].m * DT;
            p[i].vz += fz / p[i].m * DT;
            p[j].vx -= fx / p[j].m * DT;
            p[j].vy -= fy / p[j].m * DT;
            p[j].vz -= fz / p[j].m * DT;
        }
    }

    // Update the positions of the particles
    for (int i = 0; i < N; i++) {
        p[i].x += p[i].vx * DT;
        p[i].y += p[i].vy * DT;
        p[i].z += p[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    particle p[N];
    initialize_particles(p);

    // Simulate the physics for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        // Update the positions and velocities of the particles
        update_particles(p);

        // Print the positions of the particles
        for (int j = 0; j < N; j++) {
            printf("%f %f %f\n", p[j].x, p[j].y, p[j].z);
        }
        printf("\n");
    }

    return 0;
}