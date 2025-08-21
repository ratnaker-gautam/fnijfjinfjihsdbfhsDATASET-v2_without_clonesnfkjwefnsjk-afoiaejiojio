//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: enthusiastic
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
        for (int j = 0; j < num_particles; j++) {
            if (i != j) {
                double dx = particles[i].x - particles[j].x;
                double dy = particles[i].y - particles[j].y;
                double dz = particles[i].z - particles[j].z;
                double distance = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * particles[i].mass * particles[j].mass / distance;
                particles[i].ax += force * dx / particles[i].mass;
                particles[i].ay += force * dy / particles[i].mass;
                particles[i].az += force * dz / particles[i].mass;
            }
        }
    }
}

int main() {
    int num_particles = 10;
    Particle particles[num_particles];

    // Initialize the particles
    for (int i = 0; i < num_particles; i++) {
        particles[i].mass = 1.0;
        particles[i].x = i;
        particles[i].y = 0.0;
        particles[i].z = 0.0;
        particles[i].ax = 0.0;
        particles[i].ay = 0.0;
        particles[i].az = 0.0;
    }

    // Calculate the forces
    calculate_forces(particles, num_particles);

    // Print the forces
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: ax = %.2f, ay = %.2f, az = %.2f\n", i, particles[i].ax, particles[i].ay, particles[i].az);
    }

    return 0;
}