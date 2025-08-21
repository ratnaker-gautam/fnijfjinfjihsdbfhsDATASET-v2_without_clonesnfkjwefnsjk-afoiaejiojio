//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: safe
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>

#define MAX_BODIES 1000
#define G 6.674e-11

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Body;

Body bodies[MAX_BODIES];
int num_bodies;

void add_body(double mass, double x, double y, double z, double vx, double vy, double vz) {
    if (num_bodies == MAX_BODIES) {
        fprintf(stderr, "Error: too many bodies. Maximum is %d.\n", MAX_BODIES);
        exit(1);
    }
    bodies[num_bodies].mass = mass;
    bodies[num_bodies].x = x;
    bodies[num_bodies].y = y;
    bodies[num_bodies].z = z;
    bodies[num_bodies].vx = vx;
    bodies[num_bodies].vy = vy;
    bodies[num_bodies].vz = vz;
    num_bodies++;
}

void update_forces() {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].x - bodies[i].x;
            double dy = bodies[j].y - bodies[i].y;
            double dz = bodies[j].z - bodies[i].z;
            double r = sqrt(dx * dx + dy * dy + dz * dz);
            double force = G * bodies[i].mass * bodies[j].mass / (r * r);
            double ax = force * dx / r;
            double ay = force * dy / r;
            double az = force * dz / r;
            bodies[i].vx += ax * bodies[i].mass;
            bodies[i].vy += ay * bodies[i].mass;
            bodies[i].vz += az * bodies[i].mass;
            bodies[j].vx -= ax * bodies[j].mass;
            bodies[j].vy -= ay * bodies[j].mass;
            bodies[j].vz -= az * bodies[j].mass;
        }
    }
}

void update_positions() {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx;
        bodies[i].y += bodies[i].vy;
        bodies[i].z += bodies[i].vz;
    }
}

void print_bodies() {
    for (int i = 0; i < num_bodies; i++) {
        printf("%lf %lf %lf %lf %lf %lf %lf\n", bodies[i].mass, bodies[i].x, bodies[i].y, bodies[i].z, bodies[i].vx, bodies[i].vy, bodies[i].vz);
    }
}

int main() {
    // Add some bodies to the simulation.
    add_body(1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    add_body(1.0, 1.0, 0.0, 0.0, 0.0, 0.0, 0.0);
    add_body(1.0, 0.0, 1.0, 0.0, 0.0, 0.0, 0.0);
    add_body(1.0, 0.0, 0.0, 1.0, 0.0, 0.0, 0.0);

    // Run the simulation for a number of time steps.
    for (int i = 0; i < 1000; i++) {
        update_forces();
        update_positions();
    }

    // Print the final positions of the bodies.
    print_bodies();

    return 0;
}