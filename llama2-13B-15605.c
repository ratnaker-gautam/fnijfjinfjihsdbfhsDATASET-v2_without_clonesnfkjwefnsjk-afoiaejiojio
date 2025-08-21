//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define W 10 // width of the simulation
#define H 10 // height of the simulation
#define G 10 // gravity acceleration
#define F 10 // friction coefficient
#define DT 0.01 // time step
#define N 1000 // number of particles

typedef struct {
    float x; // position x
    float y; // position y
    float vx; // velocity x
    float vy; // velocity y
    float m; // mass
} particle_t;

particle_t particles[N]; // array of particles

void init_particles(void) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x = (float)rand() / RAND_MAX * W - W / 2;
        particles[i].y = (float)rand() / RAND_MAX * H - H / 2;
        particles[i].vx = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].vy = (float)rand() / RAND_MAX * 2 - 1;
        particles[i].m = 1.0;
    }
}

void simulate(void) {
    int i;
    for (i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * DT;
        particles[i].y += particles[i].vy * DT;
        particles[i].vx += G * particles[i].m * (particles[i].x - W / 2) * DT;
        particles[i].vy += G * particles[i].m * (particles[i].y - H / 2) * DT;
        particles[i].vx *= F;
        particles[i].vy *= F;
    }
}

void draw(void) {
    int i;
    for (i = 0; i < N; i++) {
        printf("Particle %d: (%.2f, %.2f) vx: %.2f vy: %.2f\n", i, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main(void) {
    srand(time(NULL));
    init_particles();
    for (int i = 0; i < 1000; i++) {
        simulate();
        draw();
    }
    return 0;
}