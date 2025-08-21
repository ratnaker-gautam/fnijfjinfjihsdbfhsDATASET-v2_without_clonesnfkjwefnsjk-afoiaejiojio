//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define N 1000000  //number of particles
#define M 100000   //number of time steps
#define G 6.674e-11 //gravitational constant

typedef struct {
    double m;  //mass
    double x;  //x-coordinate
    double y;  //y-coordinate
    double z;  //z-coordinate
    double vx; //x-velocity
    double vy; //y-velocity
    double vz; //z-velocity
} particle;

particle particles[N];

void initialize() {
    for (int i = 0; i < N; i++) {
        particles[i].m  = 1;
        particles[i].x  = (rand() / (double)RAND_MAX) * 1e12;
        particles[i].y  = (rand() / (double)RAND_MAX) * 1e12;
        particles[i].z  = (rand() / (double)RAND_MAX) * 1e12;
        particles[i].vx = 0;
        particles[i].vy = 0;
        particles[i].vz = 0;
    }
}

void calculateForces() {
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            double dx = particles[j].x - particles[i].x;
            double dy = particles[j].y - particles[i].y;
            double dz = particles[j].z - particles[i].z;
            double r  = sqrt(dx*dx + dy*dy + dz*dz);
            double f  = G * particles[i].m * particles[j].m / (r*r);
            particles[i].vx += f * dx / r;
            particles[i].vy += f * dy / r;
            particles[i].vz += f * dz / r;
            particles[j].vx -= f * dx / r;
            particles[j].vy -= f * dy / r;
            particles[j].vz -= f * dz / r;
        }
    }
}

void updatePositions() {
    for (int i = 0; i < N; i++) {
        particles[i].x += particles[i].vx * M;
        particles[i].y += particles[i].vy * M;
        particles[i].z += particles[i].vz * M;
    }
}

void calculateStatistics() {
    double meanx = 0, meany = 0, meanz = 0;
    double varx  = 0, vary  = 0, varz  = 0;
    for (int i = 0; i < N; i++) {
        meanx += particles[i].x;
        meany += particles[i].y;
        meanz += particles[i].z;
    }
    meanx /= N;
    meany /= N;
    meanz /= N;
    for (int i = 0; i < N; i++) {
        varx += (particles[i].x - meanx) * (particles[i].x - meanx);
        vary += (particles[i].y - meany) * (particles[i].y - meany);
        varz += (particles[i].z - meanz) * (particles[i].z - meanz);
    }
    varx /= N;
    vary /= N;
    varz /= N;
    printf("Mean x: %e, Variance x: %e\n", meanx, varx);
    printf("Mean y: %e, Variance y: %e\n", meany, vary);
    printf("Mean z: %e, Variance z: %e\n", meanz, varz);
}

int main() {
    initialize();
    for (int i = 0; i < M; i++) {
        calculateForces();
        updatePositions();
    }
    calculateStatistics();
    return 0;
}