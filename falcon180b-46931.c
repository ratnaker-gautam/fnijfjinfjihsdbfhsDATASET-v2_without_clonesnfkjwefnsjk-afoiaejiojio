//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define BOX_SIZE 100
#define G 6.674e-11
#define DELTA_T 0.001

struct particle {
    double x, y, z, vx, vy, vz;
};

void init_particles(struct particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (rand() % 2 - 1) * 10;
        particles[i].vy = (rand() % 2 - 1) * 10;
        particles[i].vz = (rand() % 2 - 1) * 10;
    }
}

void update_particles(struct particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * DELTA_T;
        particles[i].y += particles[i].vy * DELTA_T;
        particles[i].z += particles[i].vz * DELTA_T;
    }
}

void print_particles(struct particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("%.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));
    struct particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;
    init_particles(particles, num_particles);

    while (1) {
        update_particles(particles, num_particles);
        print_particles(particles, num_particles);
        printf("\n");
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}