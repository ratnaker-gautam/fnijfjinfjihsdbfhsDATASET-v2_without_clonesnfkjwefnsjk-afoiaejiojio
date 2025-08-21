//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define GRAVITY 9.8

int main() {
    int numParticles = 1000;
    double particleMass = 1.0;
    double particleX[numParticles];
    double particleY[numParticles];
    double particleVelX[numParticles];
    double particleVelY[numParticles];
    double particleXAccel[numParticles];
    double particleYAccel[numParticles];
    double dt = 0.01;

    srand(time(0));

    for (int i = 0; i < numParticles; i++) {
        particleX[i] = (double)rand() / RAND_MAX;
        particleY[i] = (double)rand() / RAND_MAX;
        particleVelX[i] = 0.0;
        particleVelY[i] = 0.0;
        particleXAccel[i] = 0.0;
        particleYAccel[i] = 0.0;
    }

    for (int i = 0; i < numParticles; i++) {
        particleXAccel[i] = GRAVITY * i;
    }

    for (int i = 0; i < numParticles; i++) {
        particleVelX[i] += particleXAccel[i] * dt;
        particleVelY[i] += particleYAccel[i] * dt;
        particleX[i] += particleVelX[i] * dt;
        particleY[i] += particleVelY[i] * dt;
        particleXAccel[i] = GRAVITY * i;
    }

    printf("x: ");
    for (int i = 0; i < numParticles; i++) {
        printf("%f ", particleX[i]);
    }
    printf("\ny: ");
    for (int i = 0; i < numParticles; i++) {
        printf("%f ", particleY[i]);
    }
    printf("\n");

    return 0;
}