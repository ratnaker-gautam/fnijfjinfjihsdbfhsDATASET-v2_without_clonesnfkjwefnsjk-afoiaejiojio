//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Define the mass and radius of the Earth
#define EARTH_MASS 5.972e24 // kg
#define EARTH_RADIUS 6.371e6 // m

// Define the gravitational constant
#define G 6.674e-11 // m^3 kg^-1 s^-2

// Define the time step
#define DT 1.0 // s

// Define the number of particles
#define N 1000

// Define the particle structure
typedef struct {
    double mass; // kg
    double radius; // m
    double x; // m
    double y; // m
    double z; // m
    double vx; // m/s
    double vy; // m/s
    double vz; // m/s
} particle;

// Define the particle array
particle particles[N];

// Initialize the particle array
void init_particles() {
    for (int i = 0; i < N; i++) {
        // Generate a random mass between 1 and 10 kg
        particles[i].mass = 1.0 + 9.0 * (double)rand() / RAND_MAX;

        // Generate a random radius between 0.1 and 1.0 m
        particles[i].radius = 0.1 + 0.9 * (double)rand() / RAND_MAX;

        // Generate a random position within a sphere of radius 1000 m
        double r = 1000.0 * (double)rand() / RAND_MAX;
        double theta = 2.0 * M_PI * (double)rand() / RAND_MAX;
        double phi = acos(2.0 * (double)rand() / RAND_MAX - 1.0);
        particles[i].x = r * sin(theta) * cos(phi);
        particles[i].y = r * sin(theta) * sin(phi);
        particles[i].z = r * cos(theta);

        // Generate a random velocity between -100 and 100 m/s
        particles[i].vx = -100.0 + 200.0 * (double)rand() / RAND_MAX;
        particles[i].vy = -100.0 + 200.0 * (double)rand() / RAND_MAX;
        particles[i].vz = -100.0 + 200.0 * (double)rand() / RAND_MAX;
    }
}

// Calculate the gravitational force between two particles
void calc_force(particle *p1, particle *p2) {
    // Calculate the distance between the particles
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx * dx + dy * dy + dz * dz);

    // Calculate the force between the particles
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the unit vector in the direction of the force
    double ux = dx / r;
    double uy = dy / r;
    double uz = dz / r;

    // Calculate the force on particle 1
    p1->vx += f * ux * DT / p1->mass;
    p1->vy += f * uy * DT / p1->mass;
    p1->vz += f * uz * DT / p1->mass;

    // Calculate the force on particle 2
    p2->vx -= f * ux * DT / p2->mass;
    p2->vy -= f * uy * DT / p2->mass;
    p2->vz -= f * uz * DT / p2->mass;
}

// Update the positions of the particles
void update_positions() {
    for (int i = 0; i < N; i++) {
        // Update the position of particle i
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].z += particles[i].vz * DT;
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Initialize the particle array
    init_particles();

    // Integrate the equations of motion for 1000 time steps
    for (int t = 0; t < 1000; t++) {
        // Calculate the gravitational force between all pairs of particles
        for (int i = 0; i < N; i++) {
            for (int j = i + 1; j < N; j++) {
                calc_force(&particles[i], &particles[j]);
            }
        }

        // Update the positions of the particles
        update_positions();
    }

    // Print the final positions of the particles
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}