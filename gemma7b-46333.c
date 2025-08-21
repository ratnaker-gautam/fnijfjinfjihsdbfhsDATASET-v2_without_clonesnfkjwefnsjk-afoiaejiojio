//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>

#define G 6.674e-11

typedef struct {
    double mass;
    double x;
    double y;
    double z;
} Particle;

int main() {
    Particle particles[1000];
    int nParticles = 1000;

    for (int i = 0; i < nParticles; i++) {
        particles[i].mass = rand() % 1000;
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
    }

    for (int i = 0; i < nParticles; i++) {
        for (int j = i; j < nParticles; j++) {
            double dx = particles[i].x - particles[j].x;
            double dy = particles[i].y - particles[j].y;
            double dz = particles[i].z - particles[j].z;

            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            double force = G * particles[i].mass * particles[j].mass / distance;

            double ax = force * dx / particles[j].mass;
            double ay = force * dy / particles[j].mass;
            double az = force * dz / particles[j].mass;

            particles[j].x += ax * 0.01;
            particles[j].y += ay * 0.01;
            particles[j].z += az * 0.01;
        }
    }

    for (int i = 0; i < nParticles; i++) {
        printf("Particle %d:\n", i);
        printf("Mass: %.2lf\n", particles[i].mass);
        printf("Position: (%.2lf, %.2lf, %.2lf)\n", particles[i].x, particles[i].y, particles[i].z);
        printf("\n");
    }

    return 0;
}