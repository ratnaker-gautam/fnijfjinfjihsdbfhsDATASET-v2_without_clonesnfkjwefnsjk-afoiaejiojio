//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11

typedef struct Particle {
    int id;
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Particle;

void update_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        Particle *particle = &particles[i];

        double ax = 0.0;
        double ay = 0.0;
        double az = 0.0;

        for (int j = 0; j < num_particles; j++) {
            if (i != j) {
                Particle *other_particle = &particles[j];

                double dx = particle->x - other_particle->x;
                double dy = particle->y - other_particle->y;
                double dz = particle->z - other_particle->z;

                double distance = sqrt(dx * dx + dy * dy + dz * dz);

                double force = G * particle->mass * other_particle->mass / distance;

                ax += force * dx / particle->mass;
                ay += force * dy / particle->mass;
                az += force * dz / particle->mass;
            }
        }

        particle->vx += ax * 0.01;
        particle->vy += ay * 0.01;
        particle->vz += az * 0.01;

        particle->x += particle->vx * 0.01;
        particle->y += particle->vy * 0.01;
        particle->z += particle->vz * 0.01;
    }
}

int main() {
    int num_particles = 100;

    Particle particles[num_particles];

    for (int i = 0; i < num_particles; i++) {
        particles[i].id = i;
        particles[i].mass = 1.0;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = rand() % 10;
        particles[i].vy = rand() % 10;
        particles[i].vz = rand() % 10;
    }

    int num_steps = 100000;

    for (int step = 0; step < num_steps; step++) {
        update_particles(particles, num_particles);
    }

    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (x, y, z) = (%f, %f, %f)\n", particles[i].id, particles[i].x, particles[i].y, particles[i].z);
    }

    return 0;
}