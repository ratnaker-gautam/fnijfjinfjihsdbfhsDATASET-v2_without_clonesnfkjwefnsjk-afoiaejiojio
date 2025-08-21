//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define W 5.0   // gravitational constant
#define G 6.67408e-11  // gravitational constant
#define T 1.0  // time step
#define N 100  // number of particles

// structure to hold particle information
typedef struct {
    double x;  // position x
    double y;  // position y
    double vx; // velocity x
    double vy; // velocity y
    double m;  // mass
} Particle;

// function to initialize particles
void initParticles(Particle* particles, int n) {
    for (int i = 0; i < n; i++) {
        particles[i].x = (double)rand() / RAND_MAX * 2.0 - 1.0;
        particles[i].y = (double)rand() / RAND_MAX * 2.0 - 1.0;
        particles[i].vx = 0.0;
        particles[i].vy = 0.0;
        particles[i].m = 1.0;
    }
}

// function to simulate particles
void simulateParticles(Particle* particles, int n, double t) {
    for (int i = 0; i < n; i++) {
        // calculate forces acting on particle i
        double fx = W * particles[i].m * (particles[i].x - particles[i].x);
        double fy = W * particles[i].m * (particles[i].y - particles[i].y);

        // update position and velocity
        particles[i].x += particles[i].vx * T + fx * T * T;
        particles[i].y += particles[i].vy * T + fy * T * T;

        // update velocity
        particles[i].vx += fx * T;
        particles[i].vy += fy * T;
    }
}

// main function
int main() {
    srand(time(NULL));  // seed random number generator

    // initialize particles
    Particle particles[N];
    initParticles(particles, N);

    // simulate particles for 10 seconds
    for (int t = 0; t < 10; t++) {
        simulateParticles(particles, N, t);
    }

    // print final positions and velocities
    for (int i = 0; i < N; i++) {
        printf("%.2f %.2f %.2f %.2f\n", particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }

    return 0;
}