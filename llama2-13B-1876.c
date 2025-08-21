//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define W 10.0  // Gravitational constant
#define G 6.67408e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define FPS 60  // Frames per second
#define STEPS 1000  // Simulation steps

typedef struct {
    double x;  // Position
    double y;  // Position
    double vx;  // Velocity
    double vy;  // Velocity
    double m;   // Mass
} particle_t;

void update_particles(particle_t* particles, int n) {
    for (int i = 0; i < n; i++) {
        particle_t* particle = particles + i;
        double dx = particle->vx * FPS / 1000.0;
        double dy = particle->vy * FPS / 1000.0;
        particle->x += dx;
        particle->y += dy;
        particle->vx += (W * G * particle->m) / (dx * dx + dy * dy);
        particle->vy += (W * G * particle->m) / (dx * dx + dy * dy);
    }
}

void simulate(int n, double* x, double* y) {
    srand(time(NULL));
    particle_t particles[n];
    for (int i = 0; i < n; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].y = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].m = 1.0;
    }
    for (int i = 0; i < STEPS; i++) {
        update_particles(particles, n);
    }
    for (int i = 0; i < n; i++) {
        x[i] = particles[i].x;
        y[i] = particles[i].y;
    }
}

int main() {
    int n = 10;  // Number of particles
    double x[n];
    double y[n];
    simulate(n, x, y);
    for (int i = 0; i < n; i++) {
        printf("%.2f,%.2f\n", x[i], y[i]);
    }
    return 0;
}