//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: genious
#include <stdlib.h>
#include <stdio.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define PI 3.14159265358979323846 // Pi

typedef struct {
    double x, y, z, vx, vy, vz, ax, ay, az, m;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = (rand() % 100) - 50;
        particles[i].vy = (rand() % 100) - 50;
        particles[i].vz = (rand() % 100) - 50;
        particles[i].m = rand() % 1000;
    }
}

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r > 0) {
                double F = G * particles[i].m * particles[j].m / (r * r);
                particles[i].ax -= dx * F;
                particles[i].ay -= dy * F;
                particles[i].az -= dz * F;
                particles[j].ax += dx * F;
                particles[j].ay += dy * F;
                particles[j].az += dz * F;
            }
        }
    }
}

void update_positions(Particle *particles, double dt, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f) - Mass: %d\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].m);
    }
}

int main() {
    srand(time(NULL));

    int num_particles = 100;
    Particle particles[num_particles];

    init_particles(particles, num_particles);

    while (1) {
        calculate_forces(particles, num_particles);
        update_positions(particles, 0.01, num_particles);
        print_particles(particles, num_particles);
    }

    return 0;
}