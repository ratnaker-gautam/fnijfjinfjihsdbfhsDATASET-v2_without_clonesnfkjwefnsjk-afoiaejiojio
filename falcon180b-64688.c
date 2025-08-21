//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // gravitational constant
#define DAY 86400 // seconds in a day

// structure for a celestial body
typedef struct {
    double mass; // in kg
    double x, y, z; // position in au
    double vx, vy, vz; // velocity in au/day
} Body;

// function to calculate distance between two bodies
double distance(Body a, Body b) {
    double dx = a.x - b.x;
    double dy = a.y - b.y;
    double dz = a.z - b.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

// function to calculate gravitational force between two bodies
void gravity(Body a, Body b, double dt) {
    double r = distance(a, b);
    double f = G * a.mass * b.mass / (r*r);
    double ax = f * b.x / r;
    double ay = f * b.y / r;
    double az = f * b.z / r;
    a.vx -= ax * dt;
    a.vy -= ay * dt;
    a.vz -= az * dt;
    b.vx += ax * dt;
    b.vy += ay * dt;
    b.vz += az * dt;
}

// function to update position and velocity of a body
void update(Body *b, double dt) {
    b->x += b->vx * dt;
    b->y += b->vy * dt;
    b->z += b->vz * dt;
}

// main function
int main() {
    // initialize celestial bodies
    Body sun = {0, 0, 0, 0, 0, 0};
    Body earth = {5.972e24, 1, 0, 0, 29.78, 0};

    // simulation parameters
    double dt = 3600; // time step in seconds
    int nsteps = 365*100; // number of steps for one year

    printf("Starting simulation...\n");

    for (int i = 0; i < nsteps; i++) {
        // calculate gravitational forces
        gravity(sun, earth, dt);

        // update position and velocity
        update(&sun, dt);
        update(&earth, dt);
    }

    printf("Simulation complete.\n");

    return 0;
}