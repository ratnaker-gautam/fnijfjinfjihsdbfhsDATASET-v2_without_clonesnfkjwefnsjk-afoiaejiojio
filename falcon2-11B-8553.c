//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define NUM_THREADS 4
#define PI 3.14159265359

struct planet {
    int id;
    double x, y, z;
    double vx, vy, vz;
};

typedef struct planet planet;

double distance(planet p1, planet p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    double dz = p1.z - p2.z;
    return sqrt(dx * dx + dy * dy + dz * dz);
}

void *planet_thread(void *arg) {
    planet *p = (planet *)arg;
    int id = p->id;
    double period = 1.0;
    while (1) {
        p->x += p->vx * period;
        p->y += p->vy * period;
        p->z += p->vz * period;
        p->vx += 0.1 * (rand() / (RAND_MAX + 1.0));
        p->vy += 0.1 * (rand() / (RAND_MAX + 1.0));
        p->vz += 0.1 * (rand() / (RAND_MAX + 1.0));
        period *= 2;
    }
}

int main() {
    planet planets[NUM_THREADS];
    int ids[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        planets[i].id = i;
        planets[i].x = 0;
        planets[i].y = 0;
        planets[i].z = 0;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
        ids[i] = i;
    }
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, planet_thread, (void *)&planets[ids[i]]);
    }
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }
    printf("Simulation complete!\n");
    return 0;
}