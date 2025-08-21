//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674 * pow(10,-11)
#define PI 3.14159265358979323846

// Planet structure
typedef struct {
    double x, y, z;
    double vx, vy, vz;
    double ax, ay, az;
    double mass;
} Planet;

// Create a planet at position (x, y, z) with mass m
Planet createPlanet(double x, double y, double z, double m) {
    Planet p;
    p.x = x;
    p.y = y;
    p.z = z;
    p.vx = 0;
    p.vy = 0;
    p.vz = 0;
    p.ax = 0;
    p.ay = 0;
    p.az = 0;
    p.mass = m;
    return p;
}

// Calculate the gravitational force between two planets
void gravity(Planet p1, Planet p2, double dt) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);

    double fx = -G * p1.mass * p2.mass * dx / (r*r*r);
    double fy = -G * p1.mass * p2.mass * dy / (r*r*r);
    double fz = -G * p1.mass * p2.mass * dz / (r*r*r);

    p1.ax += fx / p1.mass * dt;
    p1.ay += fy / p1.mass * dt;
    p1.az += fz / p1.mass * dt;

    p2.ax -= fx / p2.mass * dt;
    p2.ay -= fy / p2.mass * dt;
    p2.az -= fz / p2.mass * dt;
}

// Update the position and velocity of a planet
void updatePlanet(Planet p, double dt) {
    p.x += p.vx * dt;
    p.y += p.vy * dt;
    p.z += p.vz * dt;

    p.vx += p.ax * dt;
    p.vy += p.ay * dt;
    p.vz += p.az * dt;
}

// Print a planet's information
void printPlanet(Planet p) {
    printf("%.2f %.2f %.2f\n", p.x, p.y, p.z);
}

// Main function
int main() {
    srand(time(NULL));

    // Create planets
    Planet earth = createPlanet(0, 0, 0, 5.972e24);
    Planet moon = createPlanet(384400, 0, 0, 7.3477e22);

    // Simulation parameters
    double dt = 0.01;
    int steps = 100000;

    // Run simulation
    for (int i = 0; i < steps; i++) {
        gravity(earth, moon, dt);
        gravity(moon, earth, dt);
        updatePlanet(earth, dt);
        updatePlanet(moon, dt);
    }

    // Print final positions
    printf("Earth: ");
    printPlanet(earth);
    printf("Moon: ");
    printPlanet(moon);

    return 0;
}