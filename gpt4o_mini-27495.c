//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PARTICLES 100
#define TIME_STEP 0.1
#define GRAVITY 9.81

typedef struct {
    float x, y;
    float velocityX, velocityY;
    float mass;
} Particle;

void initializeParticle(Particle *particle) {
    particle->x = rand() % 100;   // Random initial position x
    particle->y = rand() % 100;   // Random initial position y
    particle->velocityX = (rand() % 200 - 100) / 10.0; // Random initial velocity x
    particle->velocityY = (rand() % 200 - 100) / 10.0; // Random initial velocity y
    particle->mass = (rand() % 10 + 1); // Random mass between 1 and 10 kg
}

void updateParticle(Particle *particle) {
    // Update position based on velocity
    particle->x += particle->velocityX * TIME_STEP;
    particle->y += particle->velocityY * TIME_STEP;

    // Update velocity to include gravity
    particle->velocityY -= GRAVITY * TIME_STEP; 
    
    // Check for collision with ground (y=0)
    if (particle->y < 0) {
        particle->y = 0;  // Reset y position to ground level
        particle->velocityY = -particle->velocityY * 0.8; // Bounce effect (80% energy retention)
    }
}

void printParticleState(Particle *particle) {
    printf("Particle Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f) | Mass: %.2f\n",
           particle->x, particle->y, particle->velocityX, particle->velocityY, particle->mass);
}

void simulateParticleSystem(int numParticles) {
    Particle particles[MAX_PARTICLES];

    for (int i = 0; i < numParticles; i++) {
        initializeParticle(&particles[i]);
    }

    for (int t = 0; t < 100; t++) { // Simulate for 100 time steps
        printf("Time: %.1f seconds\n", t * TIME_STEP);
        for (int i = 0; i < numParticles; i++) {
            updateParticle(&particles[i]);
            printParticleState(&particles[i]);
        }
        printf("\n");
        // Add a simple delay to visualize the simulation easily
        struct timespec req = {0};
        req.tv_sec = 0;
        req.tv_nsec = 50000000L; // 50 milliseconds
        nanosleep(&req, (struct timespec *)NULL);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    int numParticles = rand() % (MAX_PARTICLES - 10) + 10; // Random number of particles between 10 and 90
    printf("Simulating %d particles:\n\n", numParticles);
    simulateParticleSystem(numParticles);
    return 0;
}