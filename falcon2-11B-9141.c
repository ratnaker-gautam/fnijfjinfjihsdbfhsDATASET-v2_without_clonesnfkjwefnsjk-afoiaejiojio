//Falcon2-11B DATASET v1.0 Category: Physics simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double position[2];
} Body;

double potentialEnergy(Body *body) {
    double R = sqrt(pow(body->position[0], 2) + pow(body->position[1], 2));
    double U = -(body->mass * pow(R, 2));
    return U;
}

double kineticEnergy(Body *body) {
    double T = 0.5 * body->mass * pow(body->position[0], 2) + 0.5 * body->mass * pow(body->position[1], 2);
    return T;
}

double totalEnergy(Body *body) {
    return potentialEnergy(body) + kineticEnergy(body);
}

double updatePosition(Body *body, double dt) {
    double acc = -(body->mass * pow(body->position[0], 2)) / body->mass;
    double dx = body->position[0] + dt * acc;
    double dy = body->position[1] + dt * acc;
    body->position[0] = dx;
    body->position[1] = dy;
    return sqrt(pow(body->position[0], 2) + pow(body->position[1], 2));
}

int main() {
    srand(time(NULL));
    Body body1, body2;
    body1.mass = 1.0;
    body2.mass = 2.0;
    body1.position[0] = 0.0;
    body1.position[1] = 0.0;
    body2.position[0] = 5.0;
    body2.position[1] = 5.0;
    double dt = 0.1;
    int steps = 1000;
    for (int i = 0; i < steps; i++) {
        double energy = totalEnergy(&body1);
        printf("Step %d: %.3f\n", i, energy);
        body1.position[0] = updatePosition(&body1, dt);
        body1.position[1] = updatePosition(&body1, dt);
        body2.position[0] = updatePosition(&body2, dt);
        body2.position[1] = updatePosition(&body2, dt);
    }
    return 0;
}