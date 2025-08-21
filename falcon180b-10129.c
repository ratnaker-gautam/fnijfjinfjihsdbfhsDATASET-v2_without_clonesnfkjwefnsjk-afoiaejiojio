//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Particle;

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].ax = particles[i].ay = particles[i].az = 0;
    }

    for (int i = 0; i < num_particles; i++) {
        for (int j = i + 1; j < num_particles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);

            if (r > 0) {
                double f = G * particles[i].mass * particles[j].mass / (r * r);
                particles[i].ax += dx * f;
                particles[i].ay += dy * f;
                particles[i].az += dz * f;
                particles[j].ax -= dx * f;
                particles[j].ay -= dy * f;
                particles[j].az -= dz * f;
            }
        }
    }
}

void update_velocities(Particle *particles, double dt, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;
        particles[i].vz += particles[i].az * dt;
    }

    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%lf, %lf, %lf)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    int num_particles = 10;
    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 100;
        particles[i].y = rand() % 100;
        particles[i].z = rand() % 100;
        particles[i].vx = (rand() % 10) - 5;
        particles[i].vy = (rand() % 10) - 5;
        particles[i].vz = (rand() % 10) - 5;
        particles[i].mass = rand() % 10;
    }

    while (1) {
        calculate_forces(particles, num_particles);
        update_velocities(particles, 0.01, num_particles);
        print_particles(particles, num_particles);
    }

    return 0;
}