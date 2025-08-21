//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PARTICLES 100
#define SIMULATION_STEPS 1000
#define RADIUS 50.0
#define TIME_STEP 0.1

typedef struct {
    double x, y;        // Position
    double vx, vy;     // Velocity
} Particle;

Particle particles[NUM_PARTICLES];

void *update_particle(void *arg) {
    int id = *(int *)arg;

    for (int step = 0; step < SIMULATION_STEPS; step++) {
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (j != id) {
                double dx = particles[j].x - particles[id].x;
                double dy = particles[j].y - particles[id].y;
                double distance = sqrt(dx * dx + dy * dy);
                
                if (distance < RADIUS) {
                    // Basic attractive force towards the neighbor
                    double force = (1 - distance / RADIUS);
                    particles[id].vx += force * dx / distance;
                    particles[id].vy += force * dy / distance;
                }
            }
        }
        
        // Update position
        particles[id].x += particles[id].vx * TIME_STEP;
        particles[id].y += particles[id].vy * TIME_STEP;

        // Simple boundary condition
        if (particles[id].x < 0 || particles[id].x > 800) {
            particles[id].vx = -particles[id].vx;
        }
        if (particles[id].y < 0 || particles[id].y > 600) {
            particles[id].vy = -particles[id].vy;
        }

        usleep(1000); // Slow down simulation for visibility
    }

    return NULL;
}

void initialize_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 800;
        particles[i].y = rand() % 600;
        particles[i].vx = (rand() % 200 - 100) / 100.0;
        particles[i].vy = (rand() % 200 - 100) / 100.0;
    }
}

int main() {
    srand(time(NULL));
    initialize_particles();

    pthread_t threads[NUM_PARTICLES];
    int thread_ids[NUM_PARTICLES];

    // Create threads for each particle
    for (int i = 0; i < NUM_PARTICLES; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, update_particle, &thread_ids[i]);
    }

    // Join threads
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Output final states of particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position(%f, %f), Velocity(%f, %f)\n",
               i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }

    return 0;
}