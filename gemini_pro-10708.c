//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Global constants
static const double G = 6.674e-11; // Gravitational constant (N m^2 kg^-2)
static const double dt = 1.0; // Time step (s)

// Particle struct
typedef struct particle {
    double mass; // Mass (kg)
    double x; // Position (m)
    double y; // Position (m)
    double vx; // Velocity (m/s)
    double vy; // Velocity (m/s)
} particle;

// Initialize a particle
void init_particle(particle *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

// Calculate the force between two particles
void calc_force(particle *p1, particle *p2, double *fx, double *fy) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dist = sqrt(dx*dx + dy*dy);
    double force = G * p1->mass * p2->mass / (dist*dist);

    *fx = force * dx / dist;
    *fy = force * dy / dist;
}

// Update the velocity of a particle
void update_velocity(particle *p, double fx, double fy) {
    p->vx += fx * dt / p->mass;
    p->vy += fy * dt / p->mass;
}

// Update the position of a particle
void update_position(particle *p) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main function
int main() {
    // Number of particles
    const int N = 100;

    // Initialize the particles
    particle particles[N];
    for (int i = 0; i < N; i++) {
        init_particle(&particles[i], 1e3, rand() % 100, rand() % 100, 0, 0);
    }

    // Main loop
    for (int t = 0; t < 1000; t++) {
        // Calculate the forces between all particles
        for (int i = 0; i < N; i++) {
            for (int j = i+1; j < N; j++) {
                double fx, fy;
                calc_force(&particles[i], &particles[j], &fx, &fy);
                update_velocity(&particles[i], fx, fy);
                update_velocity(&particles[j], -fx, -fy);
            }
        }

        // Update the positions of all particles
        for (int i = 0; i < N; i++) {
            update_position(&particles[i]);
        }
    }

    // Print the final positions of all particles
    printf("Final positions of all particles:\n");
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%f, %f)\n", i, particles[i].x, particles[i].y);
    }

    return 0;
}