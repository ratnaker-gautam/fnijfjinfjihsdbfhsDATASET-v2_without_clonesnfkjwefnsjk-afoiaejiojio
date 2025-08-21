//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define TIME_STEP 0.01
#define GRAVITY -9.8
#define AIR_RESISTANCE 0.1
#define MAX_TIME 10.0

typedef struct {
    double x;     // Position in x
    double y;     // Position in y
    double vx;    // Velocity in x
    double vy;    // Velocity in y
    double mass;  // Mass of the particle
} Particle;

void update_position(Particle *p, double dt) {
    p->vx -= AIR_RESISTANCE * p->vx * dt; // applying air resistance to x velocity
    p->vy += GRAVITY * dt;                  // applying gravity to y velocity
    
    p->x += p->vx * dt;
    p->y += p->vy * dt;

    // Check for ground collision
    if (p->y < 0) {
        p->y = 0; // reset position to ground level
        p->vy = -p->vy * 0.8; // bounce with 80% of previous speed
    }
}

void initialize_particles(Particle particles[]) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 800; // Initial x position
        particles[i].y = rand() % 600; // Initial y position
        particles[i].vx = (rand() % 200 - 100) / 10.0; // Random initial x velocity
        particles[i].vy = (rand() % 200 - 100) / 10.0; // Random initial y velocity
        particles[i].mass = (rand() % 50 + 10) / 10.0; // Random mass
    }
}

void simulate(Particle particles[]) {
    double time = 0.0;

    while (time < MAX_TIME) {
        #pragma omp parallel for
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_position(&particles[i], TIME_STEP);
        }

        time += TIME_STEP;

        // Render particles
        system("clear"); // Clear the console (Linux specific)
        for (int i = 0; i < NUM_PARTICLES; i++) {
            if (particles[i].y >= 0) {
                printf("Particle %d: pos(%.2f, %.2f) vel(%.2f, %.2f)\n", 
                        i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
            }
        }

        usleep(100000); // Sleep for 0.1 seconds to simulate frame rate
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator
    
    Particle *particles = (Particle *)malloc(sizeof(Particle) * NUM_PARTICLES); // Dynamic allocation
    if (particles == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    initialize_particles(particles);
    simulate(particles);

    free(particles); // Free allocated memory
    return EXIT_SUCCESS;
}