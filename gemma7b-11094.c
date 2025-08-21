//Gemma-7B DATASET v1.0 Category: Physics simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>

#define MAX_PARTICLES 1000

typedef struct Particle {
    int x, y, z;
    double mass;
    double velocity_x, velocity_y, velocity_z;
} Particle;

void simulate_universe(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].velocity_x * 0.01;
        particles[i].y += particles[i].velocity_y * 0.01;
        particles[i].z += particles[i].velocity_z * 0.01;
    }

    for (int i = 0; i < num_particles; i++) {
        for (int j = i; j < num_particles; j++) {
            if (i != j) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                if (distance < 10) {
                    double force = 1000000 / distance;

                    particles[i].velocity_x += force * dx / particles[i].mass;
                    particles[i].velocity_y += force * dy / particles[i].mass;
                    particles[i].velocity_z += force * dz / particles[i].mass;

                    particles[j].velocity_x -= force * dx / particles[j].mass;
                    particles[j].velocity_y -= force * dy / particles[j].mass;
                    particles[j].velocity_z -= force * dz / particles[j].mass;
                }
            }
        }
    }
}

int main() {
    Particle particles[MAX_PARTICLES];
    int num_particles = 100;

    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].mass = rand() % 10;
        particles[i].velocity_x = rand() % 10;
        particles[i].velocity_y = rand() % 10;
        particles[i].velocity_z = rand() % 10;
    }

    simulate_universe(particles, num_particles);

    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: x = %d, y = %d, z = %d, mass = %.1lf\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].mass);
    }

    return 0;
}