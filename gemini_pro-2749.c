//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_BODIES 100
#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

Body bodies[NUM_BODIES];

pthread_mutex_t lock;

void *update_body(void *arg) {
    int i = (int) arg;

    while (1) {
        pthread_mutex_lock(&lock);

        // Update the body's position and velocity based on the gravitational forces from the other bodies.
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i == j) continue;

            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double dist = sqrt(dx*dx + dy*dy + dz*dz);
            double force = G * bodies[i].mass * bodies[j].mass / (dist * dist);

            double fx = force * dx / dist;
            double fy = force * dy / dist;
            double fz = force * dz / dist;

            bodies[i].vx += fx / bodies[i].mass;
            bodies[i].vy += fy / bodies[i].mass;
            bodies[i].vz += fz / bodies[i].mass;
        }

        // Update the body's position.
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
        bodies[i].z += bodies[i].vz;

        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    // Initialize the bodies.
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1000.0;
        bodies[i].x = (double) rand() / RAND_MAX;
        bodies[i].y = (double) rand() / RAND_MAX;
        bodies[i].z = (double) rand() / RAND_MAX;
        bodies[i].vx = 0.0;
        bodies[i].vy = 0.0;
        bodies[i].vz = 0.0;
    }

    // Create a thread for each body.
    pthread_t threads[NUM_BODIES];
    for (int i = 0; i < NUM_BODIES; i++) {
        pthread_create(&threads[i], NULL, update_body, (void *) i);
    }

    // Wait for all the threads to finish.
    for (int i = 0; i < NUM_BODIES; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}