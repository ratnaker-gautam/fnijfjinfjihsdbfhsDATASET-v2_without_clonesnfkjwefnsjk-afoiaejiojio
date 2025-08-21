//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define G 9.81 // Gravitational acceleration (m/s^2)
#define DT 0.01 // Time step (s)
#define NUM_PARTICLES 5
#define WORLD_WIDTH 100
#define WORLD_HEIGHT 100

typedef struct {
    double x, y;        // Position
    double vx, vy;     // Velocity
    double mass;       // Mass
    int id;            // Particle ID
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t lock;

void* update_particle(void* arg) {
    Particle* p = (Particle*)arg;

    while (1) {
        pthread_mutex_lock(&lock);
        
        // Update velocity due to gravity
        p->vy -= G * DT;

        // Update position based on velocity
        p->x += p->vx * DT;
        p->y += p->vy * DT;

        // Boundary conditions
        if (p->y < 0) {
            p->y = 0; // Reset to ground level
            p->vy = -p->vy * 0.7; // Bounce back with reduced velocity
        }
        
        if (p->x < 0 || p->x > WORLD_WIDTH) {
            p->vx = -p->vx; // Bounce back on x boundaries
        }

        pthread_mutex_unlock(&lock);

        usleep(10000); // Sleep for 10ms
    }
    return NULL;
}

void initialize_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WORLD_WIDTH;
        particles[i].y = rand() % (WORLD_HEIGHT / 2) + 50; // Start above ground
        particles[i].vx = ((rand() % 100) - 50) / 10.0; // Random horizontal velocity
        particles[i].vy = ((rand() % 100) - 50) / 10.0; // Random vertical velocity
        particles[i].mass = (rand() % 50 + 1); // Mass between 1 and 50
        particles[i].id = i;
    }
}

void print_particles() {
    printf("\nParticle States:\n");
    for (int i = 0; i < NUM_PARTICLES; i++) {
        printf("ID: %d | Position: (%.2f, %.2f) | Velocity: (%.2f, %.2f) | Mass: %.2f\n",
               particles[i].id, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy, particles[i].mass);
    }
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    pthread_t threads[NUM_PARTICLES];
    pthread_mutex_init(&lock, NULL);
    
    initialize_particles();

    // Create threads for updating each particle
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_create(&threads[i], NULL, update_particle, (void*)&particles[i]);
    }

    // Main simulation loop
    for (int t = 0; t < 1000; t++) {
        pthread_mutex_lock(&lock);
        print_particles();
        pthread_mutex_unlock(&lock);
        usleep(500000); // Sleep for 500ms
    }

    // Clean up threads (not reached in a real infinite loop)
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_cancel(threads[i]);
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);
    return 0;
}