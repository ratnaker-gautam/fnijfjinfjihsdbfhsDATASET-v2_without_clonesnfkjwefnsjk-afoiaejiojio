//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define NUM_PARTICLES 100
#define MAX_VELOCITY 5.0
#define MIN_RADIUS 5
#define MAX_RADIUS 15

typedef struct {
    float x, y;
    float vx, vy;
    int radius;
} Particle;

void initialize_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
        particles[i].vx = ((float)rand() / RAND_MAX) * (MAX_VELOCITY * 2) - MAX_VELOCITY;  // Random velocity
        particles[i].vy = ((float)rand() / RAND_MAX) * (MAX_VELOCITY * 2) - MAX_VELOCITY;  // Random velocity
        particles[i].radius = rand() % (MAX_RADIUS - MIN_RADIUS + 1) + MIN_RADIUS; // Random radius
    }
}

void update_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;

        // Check for collisions with walls
        if (particles[i].x <= particles[i].radius || particles[i].x >= WIDTH - particles[i].radius) {
            particles[i].vx = -particles[i].vx;
            printf("Bang! Particle %d bounced off the vertical wall!\n", i);
        }
        if (particles[i].y <= particles[i].radius || particles[i].y >= HEIGHT - particles[i].radius) {
            particles[i].vy = -particles[i].vy;
            printf("Crash! Particle %d bounced off the horizontal wall!\n", i);
        }
    }
}

void check_collisions(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = i + 1; j < num_particles; j++) {
            float dx = particles[i].x - particles[j].x;
            float dy = particles[i].y - particles[j].y;
            float distance = sqrt(dx * dx + dy * dy);

            if (distance < (particles[i].radius + particles[j].radius)) {
                particles[i].vx = -particles[i].vx;
                particles[i].vy = -particles[i].vy;
                particles[j].vx = -particles[j].vx;
                particles[j].vy = -particles[j].vy;
                printf("Collision! Particles %d and %d just crashed into each other!\n", i, j);
            }
        }
    }
}

void print_particles(Particle particles[], int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d -> Position: (%.2f, %.2f), Velocity: (%.2f, %.2f), Radius: %d\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].radius);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[NUM_PARTICLES];
    initialize_particles(particles, NUM_PARTICLES);
    
    printf("Initial State of Particles:\n");
    print_particles(particles, NUM_PARTICLES);
    
    // Simulation loop
    for (int step = 0; step < 200; step++) {
        printf("\nStep %d:\n", step + 1);
        update_particles(particles, NUM_PARTICLES);
        check_collisions(particles, NUM_PARTICLES);
        print_particles(particles, NUM_PARTICLES);
    }

    return 0;
}