//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11 // N m^2 / kg^2

// Define the mass of the earth
#define M_EARTH 5.972e24 // kg

// Define the radius of the earth
#define R_EARTH 6.371e6 // m

// Define the time step
#define DT 0.01 // s

// Define the number of particles
#define N 100

// Define the particle data structure
typedef struct {
    double x; // position in x-direction (m)
    double y; // position in y-direction (m)
    double z; // position in z-direction (m)
    double vx; // velocity in x-direction (m/s)
    double vy; // velocity in y-direction (m/s)
    double vz; // velocity in z-direction (m/s)
    double m; // mass (kg)
} particle;

// Initialize the particles
void initialize_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Generate random positions within a sphere of radius R_EARTH
        p[i].x = (2 * R_EARTH * ((double)rand() / RAND_MAX)) - R_EARTH;
        p[i].y = (2 * R_EARTH * ((double)rand() / RAND_MAX)) - R_EARTH;
        p[i].z = (2 * R_EARTH * ((double)rand() / RAND_MAX)) - R_EARTH;

        // Generate random velocities
        p[i].vx = 100 * ((double)rand() / RAND_MAX);
        p[i].vy = 100 * ((double)rand() / RAND_MAX);
        p[i].vz = 100 * ((double)rand() / RAND_MAX);

        // Assign masses
        p[i].m = 1000; // kg
    }
}

// Calculate the gravitational force between two particles
void calculate_force(particle *p1, particle *p2, double *fx, double *fy, double *fz) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the gravitational force
    double f = G * p1->m * p2->m / (r * r);

    // Calculate the force components
    *fx = f * dx / r;
    *fy = f * dy / r;
    *fz = f * dz / r;
}

// Update the velocities and positions of the particles
void update_particles(particle *p) {
    // Calculate the forces on each particle
    for (int i = 0; i < N; i++) {
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < N; j++) {
            if (i != j) {
                calculate_force(&p[i], &p[j], &fx, &fy, &fz);
            }
        }

        // Update the velocities
        p[i].vx += fx / p[i].m * DT;
        p[i].vy += fy / p[i].m * DT;
        p[i].vz += fz / p[i].m * DT;

        // Update the positions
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

    // Run the simulation
    for (int i = 0; i < 100000; i++) {
        // Update the particles
        update_particles(p);

        // Print the positions of the particles
        for (int j = 0; j < N; j++) {
            printf("Particle %d: (%.2f, %.2f, %.2f)\n", j, p[j].x, p[j].y, p[j].z);
        }
        printf("\n");
    }

    return 0;
}