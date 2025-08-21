//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_PARTICLES 1000
#define MAX_SPEED 10
#define BOX_SIZE 500

typedef struct {
    int id;
    double x, y, z;
    double vx, vy, vz;
} Particle;

void init_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].id = i;
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 2 - 1) * MAX_SPEED / 100;
        particles[i].vy = (rand() % 2 - 1) * MAX_SPEED / 100;
        particles[i].vz = (rand() % 2 - 1) * MAX_SPEED / 100;
    }
}

void print_particle(const Particle *particle) {
    printf("Particle %d: (%g, %g, %g)\n", particle->id, particle->x, particle->y, particle->z);
}

void move_particles(Particle *particles) {
    int i;
    for (i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx;
        particles[i].y += particles[i].vy;
        particles[i].z += particles[i].vz;
    }
}

int main() {
    srand(time(NULL));

    Particle particles[NUM_PARTICLES];
    init_particles(particles);

    while (1) {
        move_particles(particles);
        printf("Particles:\n");
        int count = 0;
        while (count < NUM_PARTICLES && particles[count].x < 0) {
            count++;
        }
        while (count < NUM_PARTICLES && particles[count].x >= 0) {
            print_particle(&particles[count]);
            count++;
        }
        printf("\n");
        sleep(1);
    }

    return 0;
}