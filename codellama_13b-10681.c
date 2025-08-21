//Code Llama-13B DATASET v1.0 Category: Physics simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Global variables
const int N = 100; // Number of particles
const double L = 100; // Length of the simulation area
const double T = 300; // Temperature

// Particle struct
typedef struct {
    double x, y; // Position
    double vx, vy; // Velocity
    double mass; // Mass
} Particle;

// Function to generate a random position
double rand_pos(void) {
    return (double)rand() / RAND_MAX * L;
}

// Function to generate a random velocity
double rand_vel(void) {
    return (double)rand() / RAND_MAX * 10 - 5;
}

// Function to initialize particles
void init_particles(Particle particles[N]) {
    for (int i = 0; i < N; i++) {
        particles[i].x = rand_pos();
        particles[i].y = rand_pos();
        particles[i].vx = rand_vel();
        particles[i].vy = rand_vel();
        particles[i].mass = 1;
    }
}

// Function to calculate the potential energy between two particles
double potential_energy(Particle p1, Particle p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dist = sqrt(dx * dx + dy * dy);
    return -1 / dist;
}

// Function to calculate the total potential energy of the system
double total_potential_energy(Particle particles[N]) {
    double energy = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            energy += potential_energy(particles[i], particles[j]);
        }
    }
    return energy;
}

// Function to calculate the kinetic energy of a particle
double kinetic_energy(Particle p) {
    return 0.5 * p.mass * (p.vx * p.vx + p.vy * p.vy);
}

// Function to calculate the total kinetic energy of the system
double total_kinetic_energy(Particle particles[N]) {
    double energy = 0;
    for (int i = 0; i < N; i++) {
        energy += kinetic_energy(particles[i]);
    }
    return energy;
}

// Function to calculate the total energy of the system
double total_energy(Particle particles[N]) {
    return total_potential_energy(particles) + total_kinetic_energy(particles);
}

// Function to simulate a single step
void simulate_step(Particle particles[N]) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dist = sqrt(dx * dx + dy * dy);
            double force = -1 / dist;
            particles[i].vx += force * dx / particles[i].mass;
            particles[i].vy += force * dy / particles[i].mass;
            particles[j].vx -= force * dx / particles[j].mass;
            particles[j].vy -= force * dy / particles[j].mass;
        }
    }
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
    }
}

// Function to print the current state of the system
void print_state(Particle particles[N]) {
    for (int i = 0; i < N; i++) {
        printf("Particle %d: (%.2f, %.2f) (%.2f, %.2f)\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

// Main function
int main(void) {
    // Initialize particles
    Particle particles[N];
    init_particles(particles);

    // Print initial state
    print_state(particles);

    // Simulate
    for (int i = 0; i < 100; i++) {
        simulate_step(particles);
    }

    // Print final state
    print_state(particles);

    return 0;
}