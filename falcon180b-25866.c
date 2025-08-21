//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: Alan Turing
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define SIZE 100
#define GRAVITY 0.1
#define DAMPING 0.5

typedef struct {
    double x, y, vx, vy;
} Particle;

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = 0; j < num_particles; j++) {
            if (i!= j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double r = sqrt(dx * dx + dy * dy);
                double force_magnitude = GRAVITY / r;
                particles[i].vx += dx * force_magnitude;
                particles[i].vy += dy * force_magnitude;
            }
        }
    }
}

void update_particles(Particle *particles, int num_particles, double time_step) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * time_step;
        particles[i].y += particles[i].vy * time_step;
        particles[i].vx *= (1 - DAMPING);
        particles[i].vy *= (1 - DAMPING);
    }
}

int main() {
    Particle particles[SIZE];
    int num_particles = 0;
    double dt = 0.01;

    while (num_particles < SIZE) {
        double x = rand() % 500 - 250;
        double y = rand() % 500 - 250;
        for (int i = 0; i < num_particles; i++) {
            double dx = particles[i].x - x;
            double dy = particles[i].y - y;
            double r = sqrt(dx * dx + dy * dy);
            if (r > 50) {
                particles[num_particles] = (Particle){x, y, 0, 0};
                num_particles++;
                break;
            }
        }
    }

    while (1) {
        calculate_forces(particles, num_particles);
        update_particles(particles, num_particles, dt);
        for (int i = 0; i < num_particles; i++) {
            printf("%.2f %.2f\n", particles[i].x, particles[i].y);
        }
        fflush(stdout);
        usleep(100000);
    }

    return 0;
}