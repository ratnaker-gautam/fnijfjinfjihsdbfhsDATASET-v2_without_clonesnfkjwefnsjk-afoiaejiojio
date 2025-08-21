//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PARTICLES 100
#define BOX_SIZE 100
#define TIME_STEP 0.01
#define GRAVITY 9.81

struct particle {
    double x, y, z;
    double vx, vy, vz;
};

void init(struct particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % BOX_SIZE;
        particles[i].y = rand() % BOX_SIZE;
        particles[i].z = rand() % BOX_SIZE;
        particles[i].vx = (double)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].vy = (double)rand() / RAND_MAX * 10.0 - 5.0;
        particles[i].vz = (double)rand() / RAND_MAX * 10.0 - 5.0;
    }
}

void update(struct particle *particles, double dt) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
        particles[i].z += particles[i].vz * dt;
    }
}

void add_forces(struct particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        for (int j = 0; j < NUM_PARTICLES; j++) {
            if (i!= j) {
                double dx = particles[j].x - particles[i].x;
                double dy = particles[j].y - particles[i].y;
                double dz = particles[j].z - particles[i].z;
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                if (r > 0) {
                    double force_magnitude = GRAVITY / (r * r);
                    particles[i].vx += dx * force_magnitude;
                    particles[i].vy += dy * force_magnitude;
                    particles[i].vz += dz * force_magnitude;
                }
            }
        }
    }
}

int main() {
    srand(time(NULL));
    struct particle particles[NUM_PARTICLES];
    init(particles);

    double t = 0.0;
    while (t < 10.0) {
        printf("t = %f\n", t);
        update(particles, TIME_STEP);
        add_forces(particles);
        t += TIME_STEP;
    }

    return 0;
}