//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BODIES 1000
#define G 6.674e-11
#define DAY 24*60*60
#define YEAR 365*DAY

typedef struct {
    double x, y, z, vx, vy, vz, mass;
} Body;

Body bodies[MAX_BODIES];
int nbodies = 0;

void init() {
    srand(time(0));
    Body earth = {0, 0, 0, 0, 0, 0, 5.972e24};
    nbodies = 1;
    bodies[0] = earth;
}

void add_body(double x, double y, double z, double vx, double vy, double vz, double mass) {
    if (nbodies >= MAX_BODIES) return;
    bodies[nbodies] = (Body){x, y, z, vx, vy, vz, mass};
    nbodies++;
}

void advance(double dt) {
    for (int i = 0; i < nbodies; i++) {
        for (int j = i+1; j < nbodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);
            double f = G * bodies[i].mass * bodies[j].mass / (r*r);
            bodies[i].vx -= dx * f;
            bodies[i].vy -= dy * f;
            bodies[i].vz -= dz * f;
            bodies[j].vx += dx * f;
            bodies[j].vy += dy * f;
            bodies[j].vz += dz * f;
        }
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
        bodies[i].z += bodies[i].vz * dt;
    }
}

void print_bodies() {
    for (int i = 0; i < nbodies; i++) {
        printf("%.6f %.6f %.6f\n", bodies[i].x, bodies[i].y, bodies[i].z);
    }
}

int main() {
    init();
    add_body(1, 0, 0, 0, 0, 0, 1); // Moon
    while (1) {
        advance(1);
        print_bodies();
        sleep(1);
    }
    return 0;
}