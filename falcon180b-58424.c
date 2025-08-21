//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define G 6.674e-11
#define DAY 24*60*60

// Struct for planet data
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double m;
} Planet;

// Function prototypes
void *orbit(void *arg);

int main() {
    // Initialize planets
    Planet sun = {0, 0, 0, 0, 0, 0, 1};
    Planet earth = {1, 0, 0, 0, 0, 0, 0.000003};
    Planet moon = {0, 0, 0, 0, 0, 0, 0.0000001};

    // Create threads for each planet
    pthread_t threads[3];
    pthread_create(&threads[0], NULL, orbit, &sun);
    pthread_create(&threads[1], NULL, orbit, &earth);
    pthread_create(&threads[2], NULL, orbit, &moon);

    // Join threads
    for (int i = 0; i < 3; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// Orbit function for each planet
void *orbit(void *arg) {
    Planet *planet = arg;

    // Simulate gravity and movement
    while (1) {
        double dx = planet->x - 0.5;
        double dy = planet->y;
        double dz = 0;
        double r = sqrt(dx*dx + dy*dy);
        double F = G * planet->m / (r*r);
        planet->ax = F * dx / r;
        planet->ay = F * dy / r;
        planet->az = 0;
        planet->vx += planet->ax * DAY;
        planet->vy += planet->ay * DAY;
        planet->vz += planet->az * DAY;
        planet->x += planet->vx * DAY;
        planet->y += planet->vy * DAY;
        planet->z += planet->vz * DAY;
    }
}