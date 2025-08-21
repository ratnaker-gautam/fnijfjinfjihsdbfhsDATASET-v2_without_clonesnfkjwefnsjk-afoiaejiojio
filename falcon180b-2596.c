//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Define a planet structure
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

// Calculate the distance between two planets
double distance(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    return sqrt(dx*dx + dy*dy + dz*dz);
}

// Calculate the gravitational force between two planets
void gravity(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dz = p2.z - p1.z;
    double d = distance(p1, p2);
    double f = G * p1.mass * p2.mass / (d*d*d);
    p1.vx -= f*dx/d;
    p1.vy -= f*dy/d;
    p1.vz -= f*dz/d;
    p2.vx += f*dx/d;
    p2.vy += f*dy/d;
    p2.vz += f*dz/d;
}

// Move a planet for a given time
void move(Planet *p, double t) {
    p->x += p->vx*t;
    p->y += p->vy*t;
    p->z += p->vz*t;
}

// Main function
int main() {
    int n = 3; // Number of planets
    Planet planets[n];

    // Initialize planets
    planets[0].mass = 1;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].z = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;
    planets[0].vz = 0;

    planets[1].mass = 2;
    planets[1].x = 1;
    planets[1].y = 0;
    planets[1].z = 0;
    planets[1].vx = 0;
    planets[1].vy = 0;
    planets[1].vz = 0;

    planets[2].mass = 3;
    planets[2].x = -1;
    planets[2].y = 0;
    planets[2].z = 0;
    planets[2].vx = 0;
    planets[2].vy = 0;
    planets[2].vz = 0;

    // Calculate gravitational forces
    for (int i=0; i<n; i++) {
        for (int j=i+1; j<n; j++) {
            gravity(planets[i], planets[j]);
        }
    }

    // Move planets
    double t = 0.1;
    for (int i=0; i<n; i++) {
        move(&planets[i], t);
    }

    // Print planet positions
    for (int i=0; i<n; i++) {
        printf("Planet %d: x=%lf y=%lf z=%lf\n", i+1, planets[i].x, planets[i].y, planets[i].z);
    }

    return 0;
}