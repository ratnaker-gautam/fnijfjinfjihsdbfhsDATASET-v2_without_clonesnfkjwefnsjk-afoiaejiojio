//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: Romeo and Juliet
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>

#define PI 3.14159265358979323846
#define WIDTH 100
#define HEIGHT 100
#define NUM_PARTICLES 1000

typedef struct {
    double x, y;
} Particle;

void initParticles(Particle *particles) {
    srand(time(NULL));
    for (int i = 0; i < NUM_PARTICLES; i++) {
        particles[i].x = rand() % WIDTH;
        particles[i].y = rand() % HEIGHT;
    }
}

void updateParticle(Particle *particle, double dt) {
    particle->x += cos(particle->y) * dt;
    particle->y += sin(particle->x) * dt;
}

void drawParticles(Particle *particles) {
    for (int i = 0; i < NUM_PARTICLES; i++) {
        int x = (int)particles[i].x;
        int y = (int)particles[i].y;
        printf("*");
    }
}

int main() {
    Particle particles[NUM_PARTICLES];
    initParticles(particles);

    while (1) {
        system("clear");
        drawParticles(particles);
        printf("\n");
        for (int i = 0; i < NUM_PARTICLES; i++) {
            updateParticle(&particles[i], 0.01);
        }
        usleep(100000);
    }

    return 0;
}