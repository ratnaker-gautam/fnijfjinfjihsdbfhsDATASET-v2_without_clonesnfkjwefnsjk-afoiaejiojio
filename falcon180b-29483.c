//Falcon-180B DATASET v1.0 Category: Physics simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant

// Define structure for a planet
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

// Function to calculate gravitational force
void calc_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * p1->mass * p2->mass / (r*r);
    p1->vx += f*dx/r;
    p1->vy += f*dy/r;
    p1->vz += f*dz/r;
    p2->vx -= f*dx/r;
    p2->vy -= f*dy/r;
    p2->vz -= f*dz/r;
}

// Function to update position and velocity
void update_planet(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
    p->z += p->vz * dt;
}

// Function to print planet info
void print_planet(Planet *p) {
    printf("%.2f %.2f %.2f\n", p->x, p->y, p->z);
}

int main() {
    // Create two planets
    Planet earth = {6e24, 0, 0, 0, 0, 0};
    Planet moon = {7.347e22, 384400, 0, 0, 0, 0};

    // Run simulation for 1000 seconds
    double dt = 1.0;
    int nsteps = 1000;
    for (int i=0; i<nsteps; i++) {
        calc_force(&earth, &moon);
        calc_force(&moon, &earth);
        update_planet(&earth, dt);
        update_planet(&moon, dt);
    }

    // Print final positions of planets
    printf("Final position of Earth: ");
    print_planet(&earth);
    printf("Final position of Moon: ");
    print_planet(&moon);

    return 0;
}