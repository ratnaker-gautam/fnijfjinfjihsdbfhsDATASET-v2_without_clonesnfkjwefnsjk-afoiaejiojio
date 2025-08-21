//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the number of particles and the time step
#define NUM_PARTICLES 1000
#define TIME_STEP 0.1

// Define the particle structure
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

// Initialize the particles
void init_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = (double)i / NUM_PARTICLES;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].vz = 0.0;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }
}

// Calculate the forces between particles
void calculate_forces(Particle *particles) {
    int i, j;
    double dx, dy, dz, r, r2, r6;
    for (i = 0; i < NUM_PARTICLES; i++) {
        for (j = i + 1; j < NUM_PARTICLES; j++) {
            dx = particles[j].x - particles[i].x;
            dy = particles[j].y - particles[i].y;
            dz = particles[j].z - particles[i].z;
            r = sqrt(dx * dx + dy * dy + dz * dz);
            r2 = r * r;
            r6 = r2 * r2 * r2;
            particles[i].ax += dx / r2;
            particles[i].ay += dy / r2;
            particles[i].az += dz / r2;
            particles[j].ax -= dx / r2;
            particles[j].ay -= dy / r2;
            particles[j].az -= dz / r2;
        }
    }
}

// Update the particle positions and velocities
void update_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].vx += particles[i].ax * TIME_STEP;
        particles[i].vy += particles[i].ay * TIME_STEP;
        particles[i].vz += particles[i].az * TIME_STEP;
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        particles[i].z += particles[i].vz * TIME_STEP;
    }
}

// Print the particle positions
void print_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

// Main function
int main() {
    Particle particles[NUM_PARTICLES];
    init_particles(particles);
    int i;
    for (i = 0; i < 1000; i++) {
        calculate_forces(particles);
        update_particles(particles);
        print_particles(particles);
    }
    return 0;
}