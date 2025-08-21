//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_PARTICLES 1000
#define BOX_SIZE 100
#define TIME_STEP 0.01
#define GRAVITY 9.8

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

Particle particles[NUM_PARTICLES];

void init_particles() {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }
}

void simulate(int thread_id) {
    int start_idx = thread_id * NUM_PARTICLES / NUM_THREADS;
    int end_idx = (thread_id + 1) * NUM_PARTICLES / NUM_THREADS;

    for (int i = start_idx; i < end_idx; i++) {
        for (int j = 0; j < NUM_PARTICLES; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r < BOX_SIZE / 2) {
                double force_mag = GRAVITY / r * r;
                particles[i].vx -= force_mag * dx / r;
                particles[i].vy -= force_mag * dy / r;
                particles[i].vz -= force_mag * dz / r;
            }
        }

        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;
        particles[i].z += particles[i].vz * TIME_STEP;
    }
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;

    srand(time(NULL));
    init_particles();

    for (int i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, simulate, (void *)i);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}