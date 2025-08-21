//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Define the structure of a planet
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

// Function to calculate the distance between two planets
double distance(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

// Function to calculate the gravitational force between two planets
void gravity(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    double r = distance(p1, p2);
    double f = G * p1.mass * p2.mass / (r*r);
    p1.ax -= dx*f;
    p1.ay -= dy*f;
    p1.az -= dz*f;
    p2.ax += dx*f;
    p2.ay += dy*f;
    p2.az += dz*f;
}

// Function to update the position and velocity of a planet
void update(Planet p, double dt) {
    p.vx += p.ax*dt;
    p.vy += p.ay*dt;
    p.vz += p.az*dt;
    p.x += p.vx*dt;
    p.y += p.vy*dt;
    p.z += p.vz*dt;
}

int main() {
    // Initialize the planets
    Planet earth = {0, 0, 0, 0, 0, 0, 5.972e24};
    Planet moon = {384400, 0, 0, 0, 0, 0, 7.347e22};

    // Simulate the gravity
    int nsteps = 1000;
    double dt = 1.0 / nsteps;
    for(int i=0; i<nsteps; i++) {
        gravity(earth, moon);
        gravity(moon, earth);
        update(earth, dt);
        update(moon, dt);
    }

    // Print the final positions
    printf("Earth: (%lf, %lf, %lf)\n", earth.x, earth.y, earth.z);
    printf("Moon: (%lf, %lf, %lf)\n", moon.x, moon.y, moon.z);

    return 0;
}