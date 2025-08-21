//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PARTICLES 10
#define MAX_X 100
#define MAX_Y 100
#define SIMULATION_STEPS 100
#define TIME_STEP 0.1
#define THRESHOLD 2.0

typedef struct {
    double x;
    double y;
    double vx;
    double vy;
    int id;
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t lock;

void* move_particle(void* arg) {
    Particle* p = (Particle*)arg;
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        // Update position
        p->x += p->vx * TIME_STEP;
        p->y += p->vy * TIME_STEP;

        // Check boundaries
        if (p->x < 0 || p->x > MAX_X) p->vx = -p->vx;
        if (p->y < 0 || p->y > MAX_Y) p->vy = -p->vy;

        // Lock the mutex for thread-safe access
        pthread_mutex_lock(&lock);
        // Collision detection with other particles
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (p->id != particles[j].id) {
                double dx = particles[j].x - p->x;
                double dy = particles[j].y - p->y;
                double distance = sqrt(dx * dx + dy * dy);
                if (distance < THRESHOLD) {
                    // Simple elastic collision response
                    p->vx = -p->vx;
                    p->vy = -p->vy;
                    particles[j].vx = -particles[j].vx;
                    particles[j].vy = -particles[j].vy;
                }
            }
        }
        pthread_mutex_unlock(&lock);

        // Delay for visualization (simulated time progression)
        usleep(100000); // Sleep for 0.1 seconds
    }
    return NULL;
}

void initialize_particle(Particle* p, int id) {
    p->x = rand() % MAX_X;
    p->y = rand() % MAX_Y;
    p->vx = (rand() % 100) / 100.0 * 2 - 1; // random velocity between -1 and 1
    p->vy = (rand() % 100) / 100.0 * 2 - 1; // random velocity between -1 and 1
    p->id = id;
}

int main() {
    srand(time(NULL));
    pthread_t threads[NUM_PARTICLES];
    pthread_mutex_init(&lock, NULL);

    // Initialize particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        initialize_particle(&particles[i], i);
    }

    // Create threads for each particle
    for (int i = 0; i < NUM_PARTICLES; i++) {
        if (pthread_create(&threads[i], NULL, move_particle, (void*)&particles[i]) != 0) {
            fprintf(stderr, "Error creating thread\n");
            return 1;
        }
    }

    // Wait for all threads to finish
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&lock);

    // Final positions of particles
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("Particle %d: Position(%.2f, %.2f)\n", particles[i].id, particles[i].x, particles[i].y);
    }

    return 0;
}