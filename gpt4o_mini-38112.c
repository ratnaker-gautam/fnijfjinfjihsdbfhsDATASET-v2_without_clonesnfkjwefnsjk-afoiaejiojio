//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_PARTICLES 10
#define TIME_STEP 0.01
#define GRAVITY -9.81
#define ITERATIONS 1000

typedef struct {
    double mass;
    double x_pos, y_pos;
    double x_vel, y_vel;
    pthread_mutex_t lock;
} Particle;

Particle particles[NUM_PARTICLES];

void* update_particle(void* arg) {
    Particle* particle = (Particle*)arg;
    for (int i = 0; i < ITERATIONS; i++) {
        // Update velocity with gravity
        pthread_mutex_lock(&particle->lock);
        particle->y_vel += GRAVITY * TIME_STEP;
        
        // Update position
        particle->x_pos += particle->x_vel * TIME_STEP;
        particle->y_pos += particle->y_vel * TIME_STEP;

        // Basic ground collision check
        if (particle->y_pos <= 0) {
            particle->y_pos = 0; // Set it on the ground
            particle->y_vel = -particle->y_vel * 0.8; // Reflect and lose energy
        }
        pthread_mutex_unlock(&particle->lock);

        // Sleep to simulate time passing
        usleep((int)(TIME_STEP * 1000000));
    }
    return NULL;
}

void print_particle_states() {
    printf("\nParticle States:\n");
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_mutex_lock(&particles[i].lock);
        printf("Particle %d: Position(%.2f, %.2f) Velocity(%.2f, %.2f)\n",
               i, particles[i].x_pos, particles[i].y_pos,
               particles[i].x_vel, particles[i].y_vel);
        pthread_mutex_unlock(&particles[i].lock);
    }
}

int main() {
    pthread_t threads[NUM_PARTICLES];

    // Initialize particles with random positions and velocities
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].mass = 1.0; // mass is irrelevant in this model
        particles[i].x_pos = rand() % 100; // Random x position between 0 and 99
        particles[i].y_pos = rand() % 100 + 50; // Random y position above ground
        particles[i].x_vel = (rand() % 20 - 10) / 10.0; // Random x velocity
        particles[i].y_vel = (rand() % 20 - 10) / 5.0; // Random initial y velocity
        pthread_mutex_init(&particles[i].lock, NULL);
    }

    // Start threads to update each particle
    for (int i = 0; i < NUM_PARTICLES; i++) {
        if (pthread_create(&threads[i], NULL, update_particle, &particles[i]) != 0) {
            fprintf(stderr, "Error creating thread for particle %d\n", i);
            return 1;
        }
    }

    // Join threads to ensure they finish before printing the states
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_join(threads[i], NULL);
    }

    print_particle_states();

    // Cleanup mutexes
    for (int i = 0; i < NUM_PARTICLES; i++) {
        pthread_mutex_destroy(&particles[i].lock);
    }

    return 0;
}