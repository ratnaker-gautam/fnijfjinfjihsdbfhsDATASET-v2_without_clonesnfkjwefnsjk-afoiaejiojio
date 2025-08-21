//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 9.81          // Gravitational constant m/s^2
#define PI 3.14159265   // Value of Pi
#define TIMESTEP 0.01   // Time step for simulation
#define MAX_PARTICLES 1000  // Maximum number of particles

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    double mass;
} Particle;

Particle particles[MAX_PARTICLES];
int num_particles = 0;

void init_particle(double x, double y, double vx, double vy, double mass) {
    if (num_particles < MAX_PARTICLES) {
        particles[num_particles].x = x;
        particles[num_particles].y = y;
        particles[num_particles].vx = vx;
        particles[num_particles].vy = vy;
        particles[num_particles].mass = mass;
        num_particles++;
    } else {
        printf("Max particles reached.\n");
    }
}

void update_position(Particle *p) {
    p->x += p->vx * TIMESTEP;
    p->y += p->vy * TIMESTEP;
}

void apply_gravity(Particle *p) {
    p->vy -= G * TIMESTEP;  // Apply gravity
}

void print_particles() {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f)\n", 
            i, particles[i].x, particles[i].y,
            particles[i].vx, particles[i].vy);
    }
}

void simulate(double total_time) {
    double time_elapsed = 0.0;

    while (time_elapsed < total_time) {
        system("clear");  // Clear console (Linux)
        for (int i = 0; i < num_particles; i++) {
            apply_gravity(&particles[i]);
            update_position(&particles[i]);
        }
        print_particles();
        time_elapsed += TIMESTEP;
        usleep((int)(TIMESTEP * 1000000));  // Sleep for timestep duration in microseconds
    }
}

int main() {
    init_particle(0.0, 100.0, 1.0, 0.0, 5.0); // Particle 1
    init_particle(50.0, 150.0, -1.5, 0.0, 3.0); // Particle 2
    init_particle(100.0, 80.0, 0.0, 0.0, 10.0); // Particle 3

    double total_simulation_time = 5.0;  // Simulate for 5 seconds
    simulate(total_simulation_time);
    
    return 0;
}