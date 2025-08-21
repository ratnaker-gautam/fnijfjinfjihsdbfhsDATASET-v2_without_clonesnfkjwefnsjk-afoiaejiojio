//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <time.h>

#define MAX_PARTICLES 1000
#define BOX_SIZE 100.0
#define TIME_STEP 0.001

typedef struct {
    double x, y, vx, vy;
} Particle;

void init_particles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % (int)(BOX_SIZE / 2 + 1) * (BOX_SIZE / 2) / 2;
        particles[i].y = rand() % (int)(BOX_SIZE / 2 + 1) * (BOX_SIZE / 2) / 2;
        particles[i].vx = rand() % 3 - 1;
        particles[i].vy = rand() % 3 - 1;
    }
}

void update_particles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x += particles[i].vx * TIME_STEP;
        particles[i].y += particles[i].vy * TIME_STEP;

        particles[i].vy += 0.1 * (BOX_SIZE / 2 - sqrt(pow(particles[i].x, 2) + pow(particles[i].y, 2)) / 2);
    }
}

void draw_particles(Particle *particles) {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        printf("Particle %d: (%lf, %lf)\n", i, particles[i].x, particles[i].y);
    }
}

int main() {
    srand(time(NULL));

    Particle particles[MAX_PARTICLES];

    init_particles(particles);

    int iteration = 0;

    while (iteration < 100) {
        update_particles(particles);
        draw_particles(particles);
        iteration++;
    }

    return EXIT_SUCCESS;
}