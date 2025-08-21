//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_BODIES 100
#define G 6.674e-11
#define DAY 24*60*60

typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Body;

Body bodies[MAX_BODIES];
int nbodies = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_BODIES; i++) {
        bodies[i].x = rand() % 1000 - 500;
        bodies[i].y = rand() % 1000 - 500;
        bodies[i].z = rand() % 1000 - 500;
        bodies[i].vx = rand() % 10 - 5;
        bodies[i].vy = rand() % 10 - 5;
        bodies[i].vz = rand() % 10 - 5;
        bodies[i].mass = rand() % 1000;
        nbodies++;
    }
}

void advance(double dt) {
    for (int i = 0; i < nbodies; i++) {
        for (int j = 0; j < nbodies; j++) {
            if (i!= j) {
                double dx = bodies[j].x - bodies[i].x;
                double dy = bodies[j].y - bodies[i].y;
                double dz = bodies[j].z - bodies[i].z;
                double r = sqrt(dx*dx + dy*dy + dz*dz);
                double force = G * bodies[i].mass * bodies[j].mass / (r*r);
                bodies[i].ax += dx * force;
                bodies[i].ay += dy * force;
                bodies[i].az += dz * force;
            }
        }
        bodies[i].vx += bodies[i].ax * dt;
        bodies[i].vy += bodies[i].ay * dt;
        bodies[i].vz += bodies[i].az * dt;
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void printbodies() {
    for (int i = 0; i < nbodies; i++) {
        printf("%f %f %f\n", bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    init();
    double dt = DAY / 1000.0;
    while (1) {
        advance(dt);
        printbodies();
        sleep(1);
    }
    return 0;
}