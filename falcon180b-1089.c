//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000 // Number of particles
#define dt 0.001 // Time step

// Particle struct
typedef struct {
    double x, y, vx, vy; // Position and velocity
} Particle;

// Function to initialize particles
void init_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x = rand() % 800 - 400;
        particles[i].y = rand() % 600 - 300;
        particles[i].vx = (rand() % 20 - 10) / 10.0;
        particles[i].vy = (rand() % 20 - 10) / 10.0;
    }
}

// Function to calculate forces between particles
void calculate_forces(Particle *particles) {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double r = sqrt(dx * dx + dy * dy);

            if (r < 100) {
                double fx = (particles[j].x - particles[i].x) / r;
                double fy = (particles[j].y - particles[i].y) / r;
                particles[i].vx += fx * 0.1;
                particles[i].vy += fy * 0.1;
            }
        }
    }
}

// Function to update particle positions
void update_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
    }
}

// Function to draw particles
void draw_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        int x = particles[i].x + 400;
        int y = particles[i].y + 300;
        printf("@%d,%d\n", x, y);
    }
}

int main() {
    srand(time(NULL)); // Seed random number generator

    Particle particles[N];
    init_particles(particles);

    while (1) {
        calculate_forces(particles);
        update_particles(particles);
        draw_particles(particles);
    }

    return 0;
}