//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define GRAVITY 9.81
#define BOUNCE_COEFFICIENT 0.5
#define MAX_PARTICLES 1000
#define MAX_TIME 10000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

int main() {
    srand(time(NULL));

    int num_particles = rand() % MAX_PARTICLES + 1;
    Particle particles[MAX_PARTICLES];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;

        particles[i].vx = rand() % 10 - 5;
        particles[i].vy = rand() % 10 - 5;
        particles[i].vz = rand() % 10 - 5;

        particles[i].ax = particles[i].vy * GRAVITY;
        particles[i].ay = particles[i].vx * GRAVITY;
        particles[i].az = particles[i].vz * GRAVITY;
    }

    double t = 0;
    while (t < MAX_TIME) {
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx * t;
            particles[i].y += particles[i].vy * t;
            particles[i].z += particles[i].vz * t;

            particles[i].vx += particles[i].ax * t;
            particles[i].vy += particles[i].ay * t;
            particles[i].vz += particles[i].az * t;

            if (particles[i].x < 0 || particles[i].x > 100 || particles[i].y < 0 || particles[i].y > 100 || particles[i].z < 0 || particles[i].z > 100) {
                particles[i].x = rand() % 100;
                particles[i].y = rand() % 100;
                particles[i].z = rand() % 100;

                particles[i].vx = rand() % 10 - 5;
                particles[i].vy = rand() % 10 - 5;
                particles[i].vz = rand() % 10 - 5;
            }
        }
        t += 0.1;
    }

    return 0;
}