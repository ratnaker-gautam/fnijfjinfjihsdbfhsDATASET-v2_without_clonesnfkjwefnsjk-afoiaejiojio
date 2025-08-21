//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: calm
#include <stdio.h>
#include <math.h>
#define NUM_BODIES 8

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Body;

Body bodies[NUM_BODIES];

void initializeBodies() {
    bodies[0].mass = 1.989e30; // Sun
    bodies[0].x = 0;
    bodies[0].y = 0;
    bodies[0].z = 0;
    bodies[0].vx = 0;
    bodies[0].vy = 0;
    bodies[0].vz = 0;

    bodies[1].mass = 5.972e24; // Earth
    bodies[1].x = 1.496e11;
    bodies[1].y = 0;
    bodies[1].z = 0;
    bodies[1].vx = 0;
    bodies[1].vy = 30000;
    bodies[1].vz = 0;

    bodies[2].mass = 1.899e27; // Jupiter
    bodies[2].x = 7.785e11;
    bodies[2].y = 0;
    bodies[2].z = 0;
    bodies[2].vx = 0;
    bodies[2].vy = 13000;
    bodies[2].vz = 0;

    bodies[3].mass = 5.685e26; // Saturn
    bodies[3].x = 1.433e12;
    bodies[3].y = 0;
    bodies[3].z = 0;
    bodies[3].vx = 0;
    bodies[3].vy = 9000;
    bodies[3].vz = 0;

    bodies[4].mass = 8.683e25; // Uranus
    bodies[4].x = 2.871e12;
    bodies[4].y = 0;
    bodies[4].z = 0;
    bodies[4].vx = 0;
    bodies[4].vy = 6800;
    bodies[4].vz = 0;

    bodies[5].mass = 1.024e26; // Neptune
    bodies[5].x = 4.504e12;
    bodies[5].y = 0;
    bodies[5].z = 0;
    bodies[5].vx = 0;
    bodies[5].vy = 5400;
    bodies[5].vz = 0;

    bodies[6].mass = 3.302e23; // Mars
    bodies[6].x = 2.279e11;
    bodies[6].y = 0;
    bodies[6].z = 0;
    bodies[6].vx = 0;
    bodies[6].vy = 24000;
    bodies[6].vz = 0;

    bodies[7].mass = 4.869e24; // Venus
    bodies[7].x = 1.082e11;
    bodies[7].y = 0;
    bodies[7].z = 0;
    bodies[7].vx = 0;
    bodies[7].vy = 35000;
    bodies[7].vz = 0;
}

double distance(Body *body1, Body *body2) {
    return sqrt(pow(body1->x - body2->x, 2) + pow(body1->y - body2->y, 2) + pow(body1->z - body2->z, 2));
}

void calculateForces() {
    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = i + 1; j < NUM_BODIES; j++) {
            double dist = distance(&bodies[i], &bodies[j]);
            double force = (6.674e-11 * bodies[i].mass * bodies[j].mass) / (dist * dist);
            double angle = atan2(bodies[j].y - bodies[i].y, bodies[j].x - bodies[i].x);
            bodies[i].vx += force * cos(angle) / bodies[i].mass;
            bodies[i].vy += force * sin(angle) / bodies[i].mass;
            bodies[j].vx -= force * cos(angle) / bodies[j].mass;
            bodies[j].vy -= force * sin(angle) / bodies[j].mass;
        }
    }
}

void updatePositions() {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].x += bodies[i].vx * 3600;
        bodies[i].y += bodies[i].vy * 3600;
        bodies[i].z += bodies[i].vz * 3600;
    }
}

int main() {
    initializeBodies();

    for (int i = 0; i < 10000; i++) {
        calculateForces();
        updatePositions();
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        printf("Body %d: (%f, %f, %f)\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}