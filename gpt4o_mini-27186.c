//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY constant_of_gravity(9.81)
#define PI 3.14159265358979323846
#define TIME_STEP 0.01
#define MAX_PARTICLES 100

typedef struct {
    double mass;
    double position[3]; // x, y, z
    double velocity[3]; // vx, vy, vz
} Particle;

double constant_of_gravity(double g) {
    return g;
}

void initializeParticle(Particle *p, double mass, double x, double y, double z) {
    p->mass = mass;
    p->position[0] = x;
    p->position[1] = y;
    p->position[2] = z;
    p->velocity[0] = 0.0;
    p->velocity[1] = 0.0;
    p->velocity[2] = 0.0;
}

void updateParticle(Particle *p, double time) {
    // Updating velocity based on gravity
    p->velocity[1] -= GRAVITY * TIME_STEP; // update y velocity
    // Updating position based on velocity
    for (int i = 0; i < 3; i++) {
        p->position[i] += p->velocity[i] * TIME_STEP;
    }
}

void displayParticle(Particle *p) {
    printf("Particle Info:\n");
    printf("Mass: %.2f kg\n", p->mass);
    printf("Position: (%.2f, %.2f, %.2f)\n", p->position[0], p->position[1], p->position[2]);
    printf("Velocity: (%.2f, %.2f, %.2f)\n", p->velocity[0], p->velocity[1], p->velocity[2]);
}

int main() {
    srand(time(NULL));

    Particle particles[MAX_PARTICLES];
    int numParticles = 5; 

    // Initialize particles with random positions and constant mass
    for (int i = 0; i < numParticles; i++) {
        double mass = (rand() % 10) + 1; // Random mass between 1 and 10 kg
        double x = (rand() % 100) - 50; // Random x between -50 and 50
        double y = (rand() % 100) + 50; // Random y starting above ground
        double z = (rand() % 100) - 50; // Random z between -50 and 50
        
        initializeParticle(&particles[i], mass, x, y, z);
    }

    double simulationTime = 5.0; // Total simulation time in seconds
    for (double t = 0; t <= simulationTime; t += TIME_STEP) {
        printf("\nTime: %.2f seconds\n", t);
        for (int i = 0; i < numParticles; i++) {
            updateParticle(&particles[i], t);
            displayParticle(&particles[i]);
        }
        printf("----------\n");
        // Simulate a delay for readability
        usleep(200000); // sleep for 0.2 seconds
    }

    return 0;
}