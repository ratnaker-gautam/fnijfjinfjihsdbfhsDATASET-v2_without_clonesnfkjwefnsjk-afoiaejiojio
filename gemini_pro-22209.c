//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: genius
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Define the gravitational constant
const double G = 6.674e-11;

// Define the mass of the Earth
const double EARTH_MASS = 5.972e24;

// Define the radius of the Earth
const double EARTH_RADIUS = 6.371e6;

// Define the time step
const double DT = 1.;

// Create a struct to represent a particle
typedef struct particle {
  double x;
  double y;
  double z;
  double v_x;
  double v_y;
  double v_z;
  double m;
} particle;

// Create an array of particles
particle particles[10];

// Initialize the particles
void initialize_particles() {
    double q = 1.602e-19;
    const double k=8.99e9;
    // Initialize the first particle
    particles[0].x = 0.;
    particles[0].y = 0.;
    particles[0].z = 0.;
    particles[0].v_x = 0.;
    particles[0].v_y = 0.;
    particles[0].v_z = 0.;
    particles[0].m = 1.;
    for (int i = 1; i < 10; i++) {
        double r = 50.*i;
        double theta = 2*M_PI*(rand()%100)/100.;
        particles[i].x = r*cos(theta);
        particles[i].y = r*sin(theta);
        particles[i].z = 0;
        particles[i].v_x = 0;
        particles[i].v_y = 0;
        particles[i].v_z = 0;
        particles[i].m = 1;
    }
}

// Calculate the force on a particle
void calculate_force(particle *p) {
    double fx=0,fy=0,fz=0;
    for (int i = 0; i < 10; i++) {
        if (i == p - particles) continue;
        double dx = p->x - particles[i].x;
        double dy = p->y - particles[i].y;
        double dz = p->z - particles[i].z;
        double r = sqrt(dx*dx + dy*dy + dz*dz);
        double f = G * p->m * particles[i].m / (r*r);
        fx += f * dx / r;
        fy += f * dy / r;
        fz += f * dz / r;
    }
    p->v_x += fx / p->m * DT;
    p->v_y += fy / p->m * DT;
    p->v_z += fz / p->m * DT;
}

// Update the position of a particle
void update_position(particle *p) {
    p->x += p->v_x * DT;
    p->y += p->v_y * DT;
    p->z += p->v_z * DT;
}

// Main function
int main() {
    // Initialize the particles
    initialize_particles();

    // Simulate the physics
    for (int i = 0; i < 1000; i++) {
        // Calculate the force on each particle
        for (int j = 0; j < 10; j++) {
            calculate_force(&particles[j]);
        }

        // Update the position of each particle
        for (int j = 0; j < 10; j++) {
            update_position(&particles[j]);
        }

        // Print the positions of the particles
        for (int j = 0; j < 10; j++) {
            printf("Particle %d: (%f, %f, %f)\n", j, particles[j].x, particles[j].y, particles[j].z);
        }

        printf("\n");
    }

    return 0;
}