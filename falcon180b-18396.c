//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 1000
#define G 6.674e-11

struct particle {
    double x, y, z, vx, vy, vz, ax, ay, az, mass;
};

void init_particles(struct particle *particles) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].vx = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vy = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].vz = (double)rand() / RAND_MAX * 10 - 5;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
        particles[i].mass = rand() % 100;
    }
}

void calculate_forces(struct particle *particles) {
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i!= j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = G * particles[i].mass * particles[j].mass / (r * r);
                particles[i].ax += dx * force;
                particles[i].ay += dy * force;
                particles[i].az += dz * force;
                particles[j].ax -= dx * force;
                particles[j].ay -= dy * force;
                particles[j].az -= dz * force;
            }
        }
    }
}

void update_particles(struct particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].vx += particles[i].ax * 0.1;
        particles[i].vy += particles[i].ay * 0.1;
        particles[i].vz += particles[i].az * 0.1;
        particles[i].ax = 0;
        particles[i].ay = 0;
        particles[i].az = 0;
    }
}

void print_particles(struct particle *particles) {
    for (int i = 0; i < N; i++) {
        printf("Particle %d: x=%lf, y=%lf, z=%lf, vx=%lf, vy=%lf, vz=%lf, mass=%d\n", i, particles[i].x, particles[i].y, particles[i].z, particles[i].vx, particles[i].vy, particles[i].vz, particles[i].mass);
    }
}

int main() {
    struct particle particles[N];
    init_particles(particles);
    for (int i = 0; i < 1000; i++) {
        calculate_forces(particles);
        update_particles(particles);
        print_particles(particles);
    }
    return 0;
}