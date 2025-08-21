//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: relaxed
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct Particle {
    double mass;
    double x;
    double y;
    double z;
    double ax;
    double ay;
    double az;
} Particle;

void calculate_forces(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        Particle *particle_i = &particles[i];
        particle_i->ax = 0.0;
        particle_i->ay = 0.0;
        particle_i->az = 0.0;

        for (int j = 0; j < num_particles; j++) {
            if (i != j) {
                Particle *particle_j = &particles[j];
                double dx = particle_i->x - particle_j->x;
                double dy = particle_i->y - particle_j->y;
                double dz = particle_i->z - particle_j->z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * particle_i->mass * particle_j->mass / distance;
                particle_i->ax += force * dx / particle_i->mass;
                particle_i->ay += force * dy / particle_i->mass;
                particle_i->az += force * dz / particle_i->mass;
            }
        }
    }
}

int main() {
    int num_particles = 10;
    Particle particles[num_particles];

    // Initialize particles
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = i;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }

    // Calculate forces
    calculate_forces(particles, num_particles);

    // Print forces
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: ax = %.2f, ay = %.2f, az = %.2f\n", i, particles[i].ax, particles[i].ay, particles[i].az);
    }

    return 0;
}