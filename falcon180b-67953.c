//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_PARTICLES 1000000
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
    int age;
} Particle;

void init_particles(Particle* particles, int num_particles) {
    srand(time(NULL));
    for (int i = 0; i < num_particles; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = 0;
        particles[i].vx = (rand() % 200) - 100;
        particles[i].vy = (rand() % 200) - 100;
        particles[i].vz = (rand() % 200) - 100;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
        particles[i].mass = rand() % 100;
        particles[i].age = 0;
    }
}

void update_particles(Particle* particles, int num_particles, double dt) {
    for (int i = 0; i < num_particles; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;

        particles[i].vx += particles[i].ax * dt;
        particles[i].vy += particles[i].ay * dt;
        particles[i].vz += particles[i].az * dt;

        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = -9.81 * particles[i].mass;

        particles[i].age++;
    }
}

void draw_particles(Particle* particles, int num_particles) {
    for (int i = 0; i < num_particles; i++) {
        printf("Particle %d: (%d, %d, %d), Age: %d\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].age);
    }
}

int main() {
    Particle particles[MAX_PARTICLES];
    int num_particles = rand() % MAX_PARTICLES + 1;

    init_particles(particles, num_particles);

    while (1) {
        update_particles(particles, num_particles, 0.01);
        draw_particles(particles, num_particles);
    }

    return 0;
}