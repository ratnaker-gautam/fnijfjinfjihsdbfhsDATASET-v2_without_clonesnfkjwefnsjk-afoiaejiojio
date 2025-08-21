//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 10000
#define MAX_STEPS 10000

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
} Particle;

void init_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;

        particles[i].vx = (rand() % 100) - 50;
        particles[i].vy = (rand() % 100) - 50;
        particles[i].vz = (rand() % 100) - 50;

        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
    }
}

void simulate_particles(Particle *particles, int num_particles, int num_steps) {
    for (int step = 0; step < num_steps; step++) {
        for (int i = 0; i < num_particles; i++) {
            particles[i].x += particles[i].vx;
            particles[i].y += particles[i].vy;
            particles[i].z += particles[i].vz;

            double distance = sqrt(particles[i].x * particles[i].x + particles[i].y * particles[i].y + particles[i].z * particles[i].z);

            if (distance > 500) {
                particles[i].vx = -particles[i].vx;
                particles[i].vy = -particles[i].vy;
                particles[i].vz = -particles[i].vz;
            }
        }
    }
}

void print_particles(Particle *particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f, %f)\n", i, particles[i].x, particles[i].y, particles[i].z);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    init_particles(particles, num_particles);
    simulate_particles(particles, num_particles, MAX_STEPS);
    print_particles(particles, num_particles);

    return 0;
}