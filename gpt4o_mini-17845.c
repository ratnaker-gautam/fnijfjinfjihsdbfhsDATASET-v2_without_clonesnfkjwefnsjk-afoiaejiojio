//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <unistd.h>

#define NUM_PARTICLES 100
#define SIMULATION_STEPS 100
#define TIME_STEP 0.01
#define GRAVITY 9.81
#define MAX_VELOCITY 10.0

typedef struct {
    double x, y;   // Position
    double vx, vy; // Velocity
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t lock;

void* update_particle(void* arg) {
    int index = *((int*)arg);
    free(arg);
    
    for (int i = 0; i < SIMULATION_STEPS; ++i) {
        // Update velocities based on gravity
        particles[index].vy += GRAVITY * TIME_STEP;
        
        // Update positions
        particles[index].x += particles[index].vx * TIME_STEP;
        particles[index].y += particles[index].vy * TIME_STEP;

        // Check for ground collision
        if (particles[index].y <= 0) {
            particles[index].y = 0;
            particles[index].vy = -particles[index].vy * 0.8; // Simple bounce
        }

        pthread_mutex_lock(&lock);
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n", 
               index, particles[index].x, particles[index].y, particles[index].vx, particles[index].vy);
        pthread_mutex_unlock(&lock);
        
        usleep(10000); // Simulate time delay for visibility
    }
    
    return NULL;
}

void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 100;                 // Random initial position x
        particles[i].y = rand() % 50;                  // Random initial position y
        particles[i].vx = ((double)rand() / RAND_MAX) * 2 * MAX_VELOCITY - MAX_VELOCITY; // Random velocity x
        particles[i].vy = ((double)rand() / RAND_MAX) * 2 * MAX_VELOCITY - MAX_VELOCITY; // Random velocity y
    }
}

int main() {
    srand(time(NULL));
    
    pthread_t threads[NUM_PARTICLES];
    pthread_mutex_init(&lock, NULL);
    init_particles();

    for (int i = 0; i < NUM_PARTICLES; i++) {
        int* index = malloc(sizeof(int));
        *index = i;
        if (pthread_create(&threads[i], NULL, update_particle, index)) {
            perror("Error creating thread");
            return 1;
        }
    }
    
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}