//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: optimized
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double ax;
    double ay;
    double az;
} Particle;

void update_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;

        for (int j = 0; j < num_particles; j++) {
            if (i != j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particles[j].mass * particles[i].mass / distance * distance;

                particles[i].ax += force * dx / particles[i].mass;
                particles[i].ay += force * dy / particles[i].mass;
                particles[i].az += force * dz / particles[i].mass;
            }
        }
    }
}

int main() {
    Particle particles[100];

    // Initialize particles
    for (int i = 0; i < 100; i++) {
        particles[i].mass = 1.0;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
    }

    // Update forces
    update_forces(particles, 100);

    // Print forces
    for (int i = 0; i < 100; i++) {
        printf("Particle %d: ax = %.2f, ay = %.2f, az = %.2f\n", i, particles[i].ax, particles[i].ay, particles[i].az);
    }

    return 0;
}