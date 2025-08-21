//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_BODIES 10
#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} body_t;

body_t bodies[NUM_BODIES];

pthread_mutex_t lock;

void *update_body(void *arg) {
    int i = *(int *)arg;

    while (1) {
        pthread_mutex_lock(&lock);

        double ax = 0, ay = 0, az = 0;
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i == j) continue;

            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;

            double r = sqrt(dx * dx + dy * dy + dz * dz);

            ax += G * bodies[j].mass * dx / (r * r * r);
            ay += G * bodies[j].mass * dy / (r * r * r);
            az += G * bodies[j].mass * dz / (r * r * r);
        }

        bodies[i].vx += ax * 1e8;
        bodies[i].vy += ay * 1e8;
        bodies[i].vz += az * 1e8;

        bodies[i].x += bodies[i].vx * 1e8;
        bodies[i].y += bodies[i].vy * 1e8;
        bodies[i].z += bodies[i].vz * 1e8;

        pthread_mutex_unlock(&lock);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].mass = 1e24;
        bodies[i].x = (rand() / (double)RAND_MAX - 0.5) * 1e12;
        bodies[i].y = (rand() / (double)RAND_MAX - 0.5) * 1e12;
        bodies[i].z = (rand() / (double)RAND_MAX - 0.5) * 1e12;

        bodies[i].vx = (rand() / (double)RAND_MAX - 0.5) * 1e4;
        bodies[i].vy = (rand() / (double)RAND_MAX - 0.5) * 1e4;
        bodies[i].vz = (rand() / (double)RAND_MAX - 0.5) * 1e4;
    }

    pthread_t threads[NUM_BODIES];
    int args[NUM_BODIES];

    pthread_mutex_init(&lock, NULL);

    for (int i = 0; i < NUM_BODIES; i++) {
        args[i] = i;
        pthread_create(&threads[i], NULL, update_body, &args[i]);
    }

    while (1) {
        pthread_mutex_lock(&lock);

        for (int i = 0; i < NUM_BODIES; i++) {
            printf("Body %d: (%.2e, %.2e, %.2e)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
        }

        pthread_mutex_unlock(&lock);

        sleep(1);
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        pthread_join(threads[i], NULL);
    }

    pthread_mutex_destroy(&lock);

    return 0;
}