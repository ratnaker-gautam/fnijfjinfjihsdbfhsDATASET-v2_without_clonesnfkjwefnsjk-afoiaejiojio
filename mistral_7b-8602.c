//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000
#define L 100
#define T 1.0

typedef struct {
    int x, y;
    int vx, vy;
} Particle;

void init_positions(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x = rand() % L;
        particles[i].y = rand() % L;
    }
}

void init_velocities(Particle *particles) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].vx = rand() % 5 - 2;
        particles[i].vy = rand() % 5 - 2;
    }
}

void update_positions(Particle *particles) {
    int i;
    double dt = 0.01;
    for (i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].vy += 0.01;
    }
}

void calculate_energy(Particle *particles, double *total_energy) {
    int i;
    double kinetic_energy = 0.0;
    for (i = 0; i < N; i++) {
        kinetic_energy += pow(particles[i].vx, 2) + pow(particles[i].vy, 2);
    }
    *total_energy = 0.5 * N * kinetic_energy;
}

int main() {
    srand(time(NULL));
    Particle particles[N];
    double total_energy;

    init_positions(particles);
    init_velocities(particles);

    int steps = 10000;
    for (int i = 0; i < steps; i++) {
        update_positions(particles);
        calculate_energy(particles, &total_energy);
        printf("Step %d: Total Energy = %.8f\n", i, total_energy);
    }

    return 0;
}