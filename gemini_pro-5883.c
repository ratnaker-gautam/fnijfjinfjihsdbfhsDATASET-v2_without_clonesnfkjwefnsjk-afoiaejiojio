//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <pthread.h>

#define G 6.674e-11
#define dt 0.001

struct planet {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
};

struct planet planets[] = {
    { 1.989e30, 0, 0, 0, 0, 0, 0 }, // Sun
    { 5.972e24, 0.387e12, 0, 0, 0, 12.22e3, 0 }, // Mercury
    { 4.867e24, 0.723e12, 0, 0, 0, 10.22e3, 0 }, // Venus
    { 5.972e24, 1.082e12, 0, 0, 0, 9.69e3, 0 }, // Earth
    { 0.642e24, 1.524e12, 0, 0, 0, 5.43e3, 0 }, // Mars
    { 1898e24, 2.279e12, 0, 0, 0, 4.44e3, 0 }, // Jupiter
    { 568e24, 2.793e12, 0, 0, 0, 3.74e3, 0 }, // Saturn
    { 86e24, 3.006e12, 0, 0, 0, 3.51e3, 0 }, // Uranus
    { 102e24, 3.952e12, 0, 0, 0, 3.15e3, 0 }, // Neptune
};

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* update_planet(void* arg) {
    struct planet* planet = (struct planet*)arg;

    while (1) {
        pthread_mutex_lock(&mutex);

        double ax = 0, ay = 0, az = 0;
        for (int i = 0; i < sizeof(planets) / sizeof(struct planet); i++) {
            if (planet == &planets[i]) continue;

            double dx = planets[i].x - planet->x;
            double dy = planets[i].y - planet->y;
            double dz = planets[i].z - planet->z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double f = G * planets[i].mass / (r * r);

            ax += f * dx / r;
            ay += f * dy / r;
            az += f * dz / r;
        }

        planet->vx += ax * dt;
        planet->vy += ay * dt;
        planet->vz += az * dt;

        planet->x += planet->vx * dt;
        planet->y += planet->vy * dt;
        planet->z += planet->vz * dt;

        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[sizeof(planets) / sizeof(struct planet)];
    for (int i = 0; i < sizeof(planets) / sizeof(struct planet); i++) {
        pthread_create(&threads[i], NULL, update_planet, &planets[i]);
    }

    for (int i = 0; i < sizeof(planets) / sizeof(struct planet); i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}