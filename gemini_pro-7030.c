//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 9.81

typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
    double fx;
    double fy;
} Particle;

void initializeParticle(Particle *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
    p->fx = 0;
    p->fy = -G * mass;
}

void calculateForces(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        for (int j = i + 1; j < numParticles; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dist = sqrt(dx * dx + dy * dy);
            double force = G * particles[i].mass * particles[j].mass / (dist * dist);
            particles[i].fx += force * dx / dist;
            particles[i].fy += force * dy / dist;
            particles[j].fx -= force * dx / dist;
            particles[j].fy -= force * dy / dist;
        }
    }
}

void updatePositions(Particle *particles, int numParticles, double dt) {
    for (int i = 0; i < numParticles; i++) {
        particles[i].vx += particles[i].fx * dt / particles[i].mass;
        particles[i].vy += particles[i].fy * dt / particles[i].mass;
        particles[i].x += particles[i].vx * dt;
        particles[i].y += particles[i].vy * dt;
    }
}

void printParticles(Particle *particles, int numParticles) {
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: (%.2f, %.2f) (%.2f, %.2f)\n", i + 1, particles[i].x, particles[i].y, particles[i].vx, particles[i].vy);
    }
}

int main() {
    int numParticles = 3;
    Particle particles[numParticles];
    initializeParticle(&particles[0], 1, 0, 0, 0, 0);
    initializeParticle(&particles[1], 1, 1, 0, 0, 0);
    initializeParticle(&particles[2], 1, 0, 1, 0, 0);

    double dt = 0.001;
    for (int i = 0; i < 10000; i++) {
        calculateForces(particles, numParticles);
        updatePositions(particles, numParticles, dt);
    }

    printParticles(particles, numParticles);

    return 0;
}