//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

// Define the maximum number of particles
#define MAX_PARTICLES 1000

// Define the gravitational constant
#define G 6.674e-11

// Define the particle structure
typedef struct particle {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} particle;

// Define the particle list
particle particles[MAX_PARTICLES];

// Define the number of particles
int num_particles;

// Define the time step
double dt = 0.001;

// Define the mutex
pthread_mutex_t mutex;

// Define the thread function
void *thread_function(void *arg) {
    // Get the particle index
    int i = (int)arg;

    // Update the particle's position and velocity
    while (1) {
        // Lock the mutex
        pthread_mutex_lock(&mutex);

        // Update the particle's position
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;

        // Update the particle's velocity
        for (int j = 0; j < num_particles; j++) {
            if (i != j) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * particles[i].mass * particles[j].mass / (r * r);
                particles[i].vx += force * dx / r * dt;
                particles[i].vy += force * dy / r * dt;
                particles[i].vz += force * dz / r * dt;
            }
        }

        // Unlock the mutex
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

// Define the main function
int main() {
    // Initialize the mutex
    pthread_mutex_init(&mutex, NULL);

    // Create the threads
    pthread_t threads[MAX_PARTICLES];
    for (int i = 0; i < num_particles; i++) {
        pthread_create(&threads[i], NULL, thread_function, (void *)i);
    }

    // Join the threads
    for (int i = 0; i < num_particles; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex
    pthread_mutex_destroy(&mutex);

    return 0;
}