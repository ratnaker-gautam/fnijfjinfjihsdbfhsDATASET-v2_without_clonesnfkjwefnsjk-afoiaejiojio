//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 100
#define TIME_STEP 0.01
#define GRAVITY 9.81

typedef struct {
    float x, y;            // Position
    float vx, vy;          // Velocity
    float mass;            // Mass
    float radius;          // Radius
} Particle;

void init_particle(Particle* p) {
    p->x = rand() % WIDTH;
    p->y = rand() % HEIGHT;
    p->vx = (float)(rand() % 100 - 50) / 10; // Random velocity between -5 and 5
    p->vy = (float)(rand() % 100 - 50) / 10; // Random velocity between -5 and 5
    p->mass = (float)(rand() % 500 + 1); // Random mass between 1 and 500
    p->radius = sqrt(p->mass); // size based on mass
}

void update_particle(Particle* p) {
    // Apply gravity
    p->vy -= GRAVITY * TIME_STEP;
    
    // Update position
    p->x += p->vx * TIME_STEP;
    p->y += p->vy * TIME_STEP;

    // Boundary conditions
    if (p->x < 0 || p->x > WIDTH) {
        p->vx = -p->vx; // Reflect on x-axis
        p->x = (p->x < 0) ? 0 : WIDTH; // Correct position
    }
    if (p->y < 0 || p->y > HEIGHT) {
        p->vy = -p->vy; // Reflect on y-axis
        p->y = (p->y < 0) ? 0 : HEIGHT; // Correct position
    }
}

void draw_particle(Particle* p) {
    printf("Particle:  Position(%.2f, %.2f)  Velocity(%.2f, %.2f)  Mass: %.2f\n", 
        p->x, p->y, p->vx, p->vy, p->mass);
}

int main() {
    srand(time(NULL));
    
    Particle particles[NUM_PARTICLES];
    
    // Initialize particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        init_particle(&particles[i]);
    }

    // Simulation loop
    for (int frame = 0; frame < 100; frame++) {
        printf("\nFrame: %d\n", frame);
        
        for (int i = 0; i < NUM_PARTICLES; i++) {
            update_particle(&particles[i]);
            draw_particle(&particles[i]);
        }

        // Simulate time passing
        usleep(100000); // Sleep for 0.1 seconds to simulate frame delay
    }

    return 0;
}