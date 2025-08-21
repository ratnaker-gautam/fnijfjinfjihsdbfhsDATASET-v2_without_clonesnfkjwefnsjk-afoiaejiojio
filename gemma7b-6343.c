//Gemma-7B DATASET v1.0 Category: Weather simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PARTICLES 1000

typedef struct Particle {
    int x, y, z;
    double dx, dy, dz;
    double r;
    double mass;
} Particle;

Particle particles[MAX_PARTICLES];

void initialize_particles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x = rand() % 1000;
        particles[i].y = rand() % 1000;
        particles[i].z = rand() % 1000;
        particles[i].dx = (rand() % 2 - 1) * 0.1;
        particles[i].dy = (rand() % 2 - 1) * 0.1;
        particles[i].dz = (rand() % 2 - 1) * 0.1;
        particles[i].r = rand() % 10;
        particles[i].mass = rand() % 10 + 1;
    }
}

void update_particles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        particles[i].x += particles[i].dx * 0.01;
        particles[i].y += particles[i].dy * 0.01;
        particles[i].z += particles[i].dz * 0.01;
        particles[i].r += particles[i].mass * 0.01;
    }
}

void draw_particles() {
    for (int i = 0; i < MAX_PARTICLES; i++) {
        printf("(");
        printf("%d, %d, %d)", particles[i].x, particles[i].y, particles[i].z);
        printf(", r = %.1lf, mass = %.1lf)\n", particles[i].r, particles[i].mass);
    }
}

int main() {
    initialize_particles();
    update_particles();
    draw_particles();

    return 0;
}