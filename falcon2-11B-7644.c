//Falcon2-11B DATASET v1.0 Category: Simulation of the Solar System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
} Particle;

Particle particles[MAX_PARTICLES];

int main() {
    srand(time(NULL));

    int num_particles = MAX_PARTICLES;
    int i;
    for (i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000 - 500;
        particles[i].y = rand() % 1000 - 500;
        particles[i].z = rand() % 1000 - 500;
        particles[i].vx = rand() % 100 - 50;
        particles[i].vy = rand() % 100 - 50;
        particles[i].vz = rand() % 100 - 50;
    }

    int num_frames = 1000;
    int frame = 0;
    while (frame < num_frames) {
        int j;
        for (j = 0; j < num_particles; j++) {
            particles[j].x += particles[j].vx;
            particles[j].y += particles[j].vy;
            particles[j].z += particles[j].vz;
        }

        for (j = 0; j < num_particles; j++) {
            double dist = sqrt(pow(particles[j].x - particles[j].x, 2) + pow(particles[j].y - particles[j].y, 2) + pow(particles[j].z - particles[j].z, 2));
            if (dist < 100) {
                particles[j].x += (particles[j].x - particles[j].x) / dist;
                particles[j].y += (particles[j].y - particles[j].y) / dist;
                particles[j].z += (particles[j].z - particles[j].z) / dist;
                particles[j].vx = 0;
                particles[j].vy = 0;
                particles[j].vz = 0;
            }
        }

        frame++;
        printf("Frame %d\n", frame);
        for (j = 0; j < num_particles; j++) {
            printf("Particle %d: (%f, %f, %f) with velocity (%f, %f, %f)\n", j, particles[j].x, particles[j].y, particles[j].z, particles[j].vx, particles[j].vy, particles[j].vz);
        }
    }

    return 0;
}