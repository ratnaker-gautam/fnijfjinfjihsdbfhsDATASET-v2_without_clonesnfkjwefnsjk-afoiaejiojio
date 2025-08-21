//MISTRAL-7B DATASET v1.0 Category: Physics simulation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#define PI 3.14159265358979323846

typedef struct {
    double x, y, z, mass;
} Particle;

typedef struct {
    double x, y, z, forceX, forceY, forceZ;
} Force;

void calcForce(Particle p1, Particle p2, Force *f) {
    double distance = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2) + pow(p1.z - p2.z, 2));
    f->forceX = (p1.mass * (p2.x - p1.x) / distance) * -1;
    f->forceY = (p1.mass * (p2.y - p1.y) / distance) * -1;
    f->forceZ = (p1.mass * (p2.z - p1.z) / distance) * -1;
}

int main(int argc, char *argv[]) {
    int numParticles = atoi(argv[1]);
    int iterations = atoi(argv[2]);
    Particle *particles = (Particle *)calloc(numParticles, sizeof(Particle));
    Force *forces = (Force *)calloc(numParticles * (numParticles - 1) / 2, sizeof(Force));

    for (int i = 0; i < numParticles; i++) {
        scanf("%lf %lf %lf %lf", &particles[i].x, &particles[i].y, &particles[i].z, &particles[i].mass);
    }

    for (int i = 0; i < iterations; i++) {
        for (int j = 0; j < numParticles - 1; j++) {
            for (int k = j + 1; k < numParticles; k++) {
                calcForce(particles[j], particles[k], &forces[j * (numParticles - 1) / 2]);
                particles[j].x += forces[j * (numParticles - 1) / 2].forceX * 0.01;
                particles[j].y += forces[j * (numParticles - 1) / 2].forceY * 0.01;
                particles[j].z += forces[j * (numParticles - 1) / 2].forceZ * 0.01;

                forces[j * (numParticles - 1) / 2].forceX = 0;
                forces[j * (numParticles - 1) / 2].forceY = 0;
                forces[j * (numParticles - 1) / 2].forceZ = 0;

                calcForce(particles[k], particles[j], &forces[k * (numParticles - 1) / 2]);
                particles[k].x += forces[k * (numParticles - 1) / 2].forceX * 0.01;
                particles[k].y += forces[k * (numParticles - 1) / 2].forceY * 0.01;
                particles[k].z += forces[k * (numParticles - 1) / 2].forceZ * 0.01;

                forces[k * (numParticles - 1) / 2].forceX = 0;
                forces[k * (numParticles - 1) / 2].forceY = 0;
                forces[k * (numParticles - 1) / 2].forceZ = 0;
            }
        }
    }

    printf("Final positions:\n");
    for (int i = 0; i < numParticles; i++) {
        printf("Particle %d: (%lf, %lf, %lf)\n", i + 1, particles[i].x, particles[i].y, particles[i].z);
    }

    free(particles);
    free(forces);

    return 0;
}