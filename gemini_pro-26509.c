//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the gravitational constant
#define G 6.674e-11

// Define the mass of the Earth
#define M 5.972e24

// Define the radius of the Earth
#define R 6.371e6

// Define the time step
#define DT 1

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
void init_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Generate random positions and velocities
        p[i].x = (double)rand() / RAND_MAX * R;
        p[i].y = (double)rand() / RAND_MAX * R;
        p[i].z = (double)rand() / RAND_MAX * R;
        p[i].vx = (double)rand() / RAND_MAX * 1000;
        p[i].vy = (double)rand() / RAND_MAX * 1000;
        p[i].vz = (double)rand() / RAND_MAX * 1000;
        
        // Generate random masses
        p[i].m = (double)rand() / RAND_MAX * 1000;
    }
}

// Update the particle positions and velocities
void update_particles(particle *p) {
    for (int i = 0; i < N; i++) {
        // Calculate the force on the particle
        double fx = 0;
        double fy = 0;
        double fz = 0;
        for (int j = 0; j < N; j++) {
            if (i == j) continue;
            
            // Calculate the distance between the particles
            double dx = p[i].x - p[j].x;
            double dy = p[i].y - p[j].y;
            double dz = p[i].z - p[j].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            
            // Calculate the force between the particles
            double f = G * p[i].m * p[j].m / (r * r);
            
            // Add the force to the particle
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }
        
        // Update the particle's position
        p[i].x += p[i].vx * DT + 0.5 * fx * DT * DT;
        p[i].y += p[i].vy * DT + 0.5 * fy * DT * DT;
        p[i].z += p[i].vz * DT + 0.5 * fz * DT * DT;
        
        // Update the particle's velocity
        p[i].vx += fx * DT;
        p[i].vy += fy * DT;
        p[i].vz += fz * DT;
    }
}

// Main function
int main() {
    // Initialize the particles
    particle p[N];
    init_particles(p);
    
    // Update the particles
    for (int i = 0; i < 1000; i++) {
        update_particles(p);
    }
    
    // Print the particle positions
    for (int i = 0; i < N; i++) {
        printf("%f %f %f\n", p[i].x, p[i].y, p[i].z);
    }
    
    return 0;
}