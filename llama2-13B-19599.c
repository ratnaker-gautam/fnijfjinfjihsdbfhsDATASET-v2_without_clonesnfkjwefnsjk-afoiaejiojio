//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N_PARTICLES 100
#define G 6.67408e-11 // Gravitational constant
#define DT 0.01 // Time step
#define W 10 // Wall strength

typedef struct {
    int id; // Particle ID
    float x; // Position x
    float y; // Position y
    float vx; // Velocity x
    float vy; // Velocity y
    float m; // Mass
} Particle;

Particle particles[N_PARTICLES];
int num_particles = 0;

void init_particles() {
    int i;
    for (i = 0; i < N_PARTICLES; i++) {
        particles[i].id = i;
        particles[i].x = (float)(i % 10) * 1.0 / 10.0 - 5.0;
        particles[i].y = (float)(i / 10) * 1.0 / 10.0 - 5.0;
        particles[i].vx = 0.1 * (float)(i % 2) - 0.2;
        particles[i].vy = 0.1 * (float)(i / 2) - 0.2;
        particles[i].m = 1.0;
        num_particles++;
    }
}

void update_particles() {
    int i;
    for (i = 0; i < num_particles; i++) {
        float ax = particles[i].vx;
        float ay = particles[i].vy;
        float fx = ax * G * (particles[i].x - particles[i].x);
        float fy = ay * G * (particles[i].y - particles[i].y);
        particles[i].x += DT * (fx + W * (particles[i].x - particles[i].x));
        particles[i].y += DT * (fy + W * (particles[i].y - particles[i].y));
        particles[i].vx += DT * ax;
        particles[i].vy += DT * ay;
    }
}

void draw_particles() {
    int i;
    for (i = 0; i < num_particles; i++) {
        printf("Particle %d: (%f, %f) vx: %f vy: %f\n", particles[i].id, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    srand(time(0));
    init_particles();
    for (int i = 0; i < 1000; i++) {
        update_particles();
        draw_particles();
    }
    return 0;
}