//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PARTICLES 100
#define BOX_SIZE 100
#define PARTICLE_SIZE 2

typedef struct {
    int x, y;
    double vx, vy;
} Particle;

void init_particles(Particle* particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX - 0.5;
        particles[i].vy = (double)rand() / RAND_MAX - 0.5;
    }
}

void update_particles(Particle* particles, double dt) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        if (particles[i].x < 0) {
            particles[i].x = BOX_SIZE - 1;
        } else if (particles[i].x >= BOX_SIZE) {
            particles[i].x = 0;
        }
        if (particles[i].y < 0) {
            particles[i].y = BOX_SIZE - 1;
        } else if (particles[i].y >= BOX_SIZE) {
            particles[i].y = 0;
        }
    }
}

void print_particles(Particle* particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        printf("(%d, %d)\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(0));
    Particle particles[MAX_PARTICLES];
    init_particles(particles);

    while (1) {
        system("clear");
        print_particles(particles);
        update_particles(particles, 0.1);
        usleep(100000);
    }

    return 0;
}