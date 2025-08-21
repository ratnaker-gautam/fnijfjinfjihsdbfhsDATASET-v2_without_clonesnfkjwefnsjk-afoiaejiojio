//Falcon-180B DATASET v1.0 Category: Simulation of the Solar System ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // gravitational constant
#define DAY 24*60*60 // 1 day in seconds

// structure for a planet
typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} Planet;

// function to calculate force between two planets
void calc_force(Planet* p1, Planet* p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double dz = p2->z - p1->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double fx = -G*p1->mass*p2->mass*dx/pow(r, 3);
    double fy = -G*p1->mass*p2->mass*dy/pow(r, 3);
    double fz = -G*p1->mass*p2->mass*dz/pow(r, 3);
    p1->vx += fx/p1->mass;
    p1->vy += fy/p1->mass;
    p1->vz += fz/p1->mass;
    p2->vx -= fx/p2->mass;
    p2->vy -= fy/p2->mass;
    p2->vz -= fz/p2->mass;
}

// function to update position and velocity of a planet
void update_planet(Planet* p) {
    p->x += p->vx*DAY;
    p->y += p->vy*DAY;
    p->z += p->vz*DAY;
}

// main function
int main() {
    Planet sun = {1e30, 0, 0, 0, 0, 0}; // mass of sun, position and velocity
    Planet earth = {1e24, 1e8, 0, 0, 0, 0}; // mass of earth, position and velocity
    Planet moon = {1e22, 1e8, 0, 0, 0, 0}; // mass of moon, position and velocity

    int i;
    for (i = 0; i < 100; i++) {
        calc_force(&sun, &earth);
        calc_force(&sun, &moon);
        calc_force(&earth, &moon);
        update_planet(&earth);
        update_planet(&moon);
    }

    printf("Final position of Earth: (%g, %g, %g)\n", earth.x, earth.y, earth.z);
    printf("Final position of Moon: (%g, %g, %g)\n", moon.x, moon.y, moon.z);

    return 0;
}