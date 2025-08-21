//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define dt 0.01 // Time step (s)
#define N 100 // Number of particles

// Particle structure
typedef struct {
    double m; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double z; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
    double vz; // Velocity (m/s)
} Particle;

// Function to calculate the force between two particles
void calcForce(Particle *p1, Particle *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->m * p2->m / (r*r);
    p1->vx += f * dx / r * dt;
    p1->vy += f * dy / r * dt;
    p1->vz += f * dz / r * dt;
    p2->vx -= f * dx / r * dt;
    p2->vy -= f * dy / r * dt;
    p2->vz -= f * dz / r * dt;
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create an array of particles
    Particle particles[N];

    // Initialize the particles
    for (int i = 0; i < N; i++) {
        particles[i].m = (double)rand() / RAND_MAX;
        particles[i].x = (double)rand() / RAND_MAX;
        particles[i].y = (double)rand() / RAND_MAX;
        particles[i].z = (double)rand() / RAND_MAX;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
    }

    // Run the simulation
    for (int t = 0; t < 1000; t++) {
        // Calculate the forces between all pairs of particles
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                calcForce(&particles[i], &particles[j]);
            }
        }

        // Update the positions and velocities of the particles
        for (int i = 0; i < N; i++) {
            particles[i].x += particles[i].vx * dt;
            particles[i].y += particles[i].vy * dt;
            particles[i].z += particles[i].vz * dt;
        }

        // Print the positions of the particles
        for (int i = 0; i < N; i++) {
            printf("%d %lf %lf %lf\n", i, particles[i].x, particles[i].y, particles[i].z);
        }

        printf("\n");
    }

    return 0;
}