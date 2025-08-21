//LLAMA2-13B DATASET v1.0 Category: Physics simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define GRAVITY 9.8
#define FPS 60

typedef struct {
    float x;
    float y;
    float vx;
    float vy;
} Particle;

typedef struct {
    Particle particles[100];
    int numParticles;
} Simulation;

void initSimulation(Simulation *simulation) {
    int i;
    for (i = 0; i < 100; i++) {
        Particle *particle = &simulation->particles[i];
        particle->x = (float)rand() / RAND_MAX * WIDTH;
        particle->y = (float)rand() / RAND_MAX * HEIGHT;
        particle->vx = (float)rand() / RAND_MAX * 2 - 1;
        particle->vy = (float)rand() / RAND_MAX * 2 - 1;
    }
    simulation->numParticles = 100;
}

void updateSimulation(Simulation *simulation, float deltaTime) {
    int i;
    for (i = 0; i < simulation->numParticles; i++) {
        Particle *particle = &simulation->particles[i];
        particle->x += particle->vx * deltaTime;
        particle->y += particle->vy * deltaTime;
        particle->vx += GRAVITY * deltaTime;
        particle->vy += GRAVITY * deltaTime;
        if (particle->x < 0 || particle->x > WIDTH ||
                particle->y < 0 || particle->y > HEIGHT) {
            particle->vx = (float)rand() / RAND_MAX * 2 - 1;
            particle->vy = (float)rand() / RAND_MAX * 2 - 1;
        }
    }
}

void drawSimulation(Simulation *simulation, float deltaTime) {
    int i;
    for (i = 0; i < simulation->numParticles; i++) {
        Particle *particle = &simulation->particles[i];
        printf("%.2f,%.2f", particle->x, particle->y);
        if (i % 10 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

int main() {
    Simulation simulation;
    initSimulation(&simulation);
    float deltaTime = 1.0 / FPS;
    while (1) {
        updateSimulation(&simulation, deltaTime);
        drawSimulation(&simulation, deltaTime);
        usleep(1000 * 1000); // 1000 Hz
    }
    return 0;
}