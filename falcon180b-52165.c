//Falcon-180B DATASET v1.0 Category: Planet Gravity Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67e-11 // gravitational constant

// struct to represent a planet
typedef struct {
    double mass; // mass of the planet
    double x, y, z; // position in 3D space
    double vx, vy, vz; // velocity in 3D space
} Planet;

// function to calculate the acceleration of a planet due to gravity
void gravity(Planet* a, Planet* b, double dt) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double r = sqrt(dx*dx + dy*dy + dz*dz);
    double f = G * a->mass * b->mass / (r*r);
    double ax = f*dx/r;
    double ay = f*dy/r;
    double az = f*dz/r;
    a->vx += ax*dt;
    a->vy += ay*dt;
    a->vz += az*dt;
}

// function to update the position of a planet based on its velocity
void update(Planet* p, double dt) {
    p->x += p->vx*dt;
    p->y += p->vy*dt;
    p->z += p->vz*dt;
}

// main function
int main() {
    int n = 3; // number of planets
    Planet planets[n];
    for(int i=0; i<n; i++) {
        planets[i].mass = rand()%100; // random mass between 1 and 100
        planets[i].x = rand()%1000 - 500; // random position between -500 and 500
        planets[i].y = rand()%1000 - 500;
        planets[i].z = rand()%1000 - 500;
        planets[i].vx = 0;
        planets[i].vy = 0;
        planets[i].vz = 0;
    }

    double dt = 0.01; // time step
    int steps = 1000; // number of steps

    for(int i=0; i<steps; i++) {
        for(int j=0; j<n; j++) {
            for(int k=j+1; k<n; k++) {
                gravity(&planets[j], &planets[k], dt);
            }
            update(&planets[j], dt);
        }
        printf("Step %d\n", i);
        for(int j=0; j<n; j++) {
            printf("Planet %d: (%f,%f,%f), mass %d\n", j, planets[j].x, planets[j].y, planets[j].z, planets[j].mass);
        }
    }

    return 0;
}