//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10000 // number of particles
#define dt 0.001 // time step
#define pi 3.14159265358979323846 // pi

typedef struct {
    double x, y, vx, vy; // position and velocity
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x = (double)i / N * 2 * pi; // uniformly distribute particles on a circle
        particles[i].y = 0.0;
        particles[i].vx = cos(particles[i].x); // set initial velocity along the circle
        particles[i].vy = sin(particles[i].x);
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * dt; // update position
        particles[i].y += particles[i].vy * dt;
        particles[i].vx += -sin(particles[i].x - pi / 2) * dt; // add damping force
        particles[i].vy += -cos(particles[i].x - pi / 2) * dt;
    }
}

void draw_particles(Particle *particles) {
    for (int i = 0; i < N; i++) {
        printf("(%f,%f)\n", particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));
    Particle particles[N];
    init_particles(particles);

    int frames = 100;
    for (int i = 0; i < frames; i++) {
        update_particles(particles);
        draw_particles(particles);
    }

    return 0;
}