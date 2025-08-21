//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of particles
#define NUM_PARTICLES 1000

// Define the size of the simulation box
#define BOX_SIZE 100

// Define the time step
#define TIME_STEP 0.01

// Define the maximum velocity of particles
#define MAX_VELOCITY 10

// Define the particle structure
struct particle {
    double x;
    double y;
    double vx;
    double vy;
};

// Initialize the particle positions and velocities
void init_particles(struct particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = rand() % MAX_VELOCITY * 2 - MAX_VELOCITY;
        particles[i].vy = rand() % MAX_VELOCITY * 2 - MAX_VELOCITY;
    }
}

// Calculate the forces between particles
void calculate_forces(struct particle *particles) {
    int i, j;
    double dx, dy, r, force_x, force_y;
    for (i = 0; i < NUM_PARTICLES; i++) {
        for (j = i + 1; j < NUM_PARTICLES; j++) {
            dx = particles[j].x - particles[i].x;
            dy = particles[j].y - particles[i].y;
            r = sqrt(dx * dx + dy * dy);
            if (r < 20) {
                force_x = dx / r;
                force_y = dy / r;
                particles[i].vx -= force_x;
                particles[i].vy -= force_y;
                particles[j].vx += force_x;
                particles[j].vy += force_y;
            }
        }
    }
}

// Update the particle positions and velocities
void update_particles(struct particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        if (particles[i].x < 0) {
            particles[i].x = BOX_SIZE;
        } else if (particles[i].x > BOX_SIZE) {
            particles[i].x = 0;
        }
        if (particles[i].y < 0) {
            particles[i].y = BOX_SIZE;
        } else if (particles[i].y > BOX_SIZE) {
            particles[i].y = 0;
        }
    }
}

// Print the particle positions
void print_particles(struct particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        printf("%.2f %.2f\n", particles[i].x, particles[i].y);
    }
}

// Main function
int main() {
    srand(time(NULL));
    struct particle particles[NUM_PARTICLES];
    init_particles(particles);
    int i;
    for (i = 0; i < 10000; i++) {
        calculate_forces(particles);
        update_particles(particles);
        print_particles(particles);
    }
    return 0;
}