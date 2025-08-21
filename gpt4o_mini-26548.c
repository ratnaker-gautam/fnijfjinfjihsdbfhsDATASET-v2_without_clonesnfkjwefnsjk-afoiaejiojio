//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 0.01 // Time step for the simulation
#define NUM_PARTICLES 5 // Number of particles

typedef struct {
    double mass;
    double position[2]; // x, y
    double velocity[2]; // vx, vy
} Particle;

void initialize_particles(Particle particles[], int num);
void compute_forces(Particle particles[], int num);
void update_particles(Particle particles[], int num);
void print_particles(const Particle particles[], int num);

int main() {
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles, NUM_PARTICLES);

    for (int step = 0; step < 1000; step++) {
        compute_forces(particles, NUM_PARTICLES);
        update_particles(particles, NUM_PARTICLES);
        print_particles(particles, NUM_PARTICLES);
    }

    return 0;
}

void initialize_particles(Particle particles[], int num) {
    for (int i = 0; i < num; i++) {
        particles[i].mass = (rand() % 100 + 1) / 10.0; // Random mass between 0.1 kg and 10 kg
        particles[i].position[0] = rand() % 200 - 100; // Random x position between -100 and 100
        particles[i].position[1] = rand() % 200 - 100; // Random y position between -100 and 100
        particles[i].velocity[0] = (rand() % 200 - 100) / 100.0; // Random x velocity
        particles[i].velocity[1] = (rand() % 200 - 100) / 100.0; // Random y velocity
    }
}

void compute_forces(Particle particles[], int num) {
    for (int i = 0; i < num; i++) {
        double netForce[2] = {0.0, 0.0};

        for (int j = 0; j < num; j++) {
            if (i != j) {
                double dx = particles[j].position[0] - particles[i].position[0];
                double dy = particles[j].position[1] - particles[i].position[1];
                double distance = sqrt(dx * dx + dy * dy);
                if (distance == 0) continue; // Avoid division by zero

                double force = (G * particles[i].mass * particles[j].mass) / (distance * distance);
                netForce[0] += force * (dx / distance); // Force component in x
                netForce[1] += force * (dy / distance); // Force component in y
            }
        }
        
        particles[i].velocity[0] += netForce[0] / particles[i].mass * TIME_STEP; // Update velocity based on net force
        particles[i].velocity[1] += netForce[1] / particles[i].mass * TIME_STEP; // Update velocity based on net force
    }
}

void update_particles(Particle particles[], int num) {
    for (int i = 0; i < num; i++) {
        particles[i].position[0] += particles[i].velocity[0] * TIME_STEP; // Update position based on velocity
        particles[i].position[1] += particles[i].velocity[1] * TIME_STEP; // Update position based on velocity
    }
}

void print_particles(const Particle particles[], int num) {
    printf("Particle state:\n");
    for (int i = 0; i < num; i++) {
        printf("Particle %d: Mass: %.2f kg, Position: (%.2f, %.2f), Velocity: (%.2f, %.2f)\n",
            i, particles[i].mass, particles[i].position[0], particles[i].position[1], 
            particles[i].velocity[0], particles[i].velocity[1]);
    }
    printf("\n");
}