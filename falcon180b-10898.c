//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_PARTICLES 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

Particle particles[NUM_PARTICLES];
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *update_particle(void *arg) {
    int i = *((int *) arg);
    while (1) {
        pthread_mutex_lock(&mutex);
        particles[i].vx += particles[i].ax;
        particles[i].vy += particles[i].ay;
        particles[i].vz += particles[i].az;
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].z += particles[i].vz;
        pthread_mutex_unlock(&mutex);
        usleep(10000); // sleep for 10 microseconds
    }
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, j;

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, update_particle, (void *) &i);
    }

    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;
        particles[i].vx = (rand() % 10) - 5;
        particles[i].vy = (rand() % 10) - 5;
        particles[i].vz = (rand() % 10) - 5;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}