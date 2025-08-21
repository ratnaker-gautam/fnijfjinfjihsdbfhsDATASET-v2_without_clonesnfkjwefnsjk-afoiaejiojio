//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant
#define DAY 86400 // Seconds in a day

// Struct for a planet
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

// Function to calculate gravitational force between two planets
void gravity(Planet a, Planet b) {
    double dx = b.x - a.x;
    double dy = b.y - a.y;
    double dz = b.z - a.z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * a.mass * b.mass / (r*r);
    a.vx -= f*dx/r;
    a.vy -= f*dy/r;
    a.vz -= f*dz/r;
    b.vx += f*dx/r;
    b.vy += f*dy/r;
    b.vz += f*dz/r;
}

// Function to update position and velocity of a planet
void update(Planet p, double dt) {
    p.x += p.vx*dt;
    p.y += p.vy*dt;
    p.z += p.vz*dt;
}

// Main function
int main() {
    srand(time(0));
    Planet sun, earth, moon;
    sun.mass = 1;
    sun.x = 0;
    sun.y = 0;
    sun.z = 0;
    sun.vx = 0;
    sun.vy = 0;
    sun.vz = 0;
    earth.mass = 0.0003;
    earth.x = 1;
    earth.y = 0;
    earth.z = 0;
    earth.vx = 0;
    earth.vy = 0;
    earth.vz = 0;
    moon.mass = 0.000012;
    moon.x = 1.2;
    moon.y = 0;
    moon.z = 0;
    moon.vx = 0;
    moon.vy = 0;
    moon.vz = 0;
    int i;
    for(i=0;i<100000;i++) {
        gravity(earth, sun);
        gravity(moon, earth);
        gravity(moon, sun);
        update(earth, DAY/365.25);
        update(moon, DAY/365.25);
    }
    return 0;
}