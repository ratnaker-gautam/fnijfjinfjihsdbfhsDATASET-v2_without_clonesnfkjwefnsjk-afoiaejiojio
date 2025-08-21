//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct {
    double mass;
    double x;
    double y;
    double z;
    double vx;
    double vy;
    double vz;
} Body;

typedef struct {
    int nbodies;
    Body *bodies;
    double dt;
    double G;
} SolarSystem;

int main() {
    srand(time(NULL));

    double sun_mass = 1.989e30;
    double earth_mass = 5.972e24;
    double moon_mass = 7.348e22;
    double mars_mass = 6.417e23;
    double dt = 86400;
    double G = 6.674e-11;

    Body sun = {
        .mass = sun_mass,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0,
    };

    Body earth = {
        .mass = earth_mass,
        .x = 1.5e8,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 30e3,
        .vz = 0,
    };

    Body moon = {
        .mass = moon_mass,
        .x = 1.5e8 + 3.844e5,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 30e3,
        .vz = 0,
    };

    Body mars = {
        .mass = mars_mass,
        .x = 2.3e8,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 24e3,
        .vz = 0,
    };

    Body bodies[] = {sun, earth, moon, mars};
    int nbodies = sizeof(bodies) / sizeof(Body);

    SolarSystem solar_system = {
        .nbodies = nbodies,
        .bodies = bodies,
        .dt = dt,
        .G = G,
    };

    for (int i = 0; i < 10000; i++) {
        for (int j = 0; j < nbodies; j++) {
            // Calculate the gravitational force on body j
            double fx = 0;
            double fy = 0;
            double fz = 0;
            for (int k = 0; k < nbodies; k++) {
                if (j == k) continue;

                double dx = bodies[k].x - bodies[j].x;
                double dy = bodies[k].y - bodies[j].y;
                double dz = bodies[k].z - bodies[j].z;

                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double F = G * bodies[j].mass * bodies[k].mass / (r * r * r);

                fx += F * dx / r;
                fy += F * dy / r;
                fz += F * dz / r;
            }

            // Update the velocity of body j
            bodies[j].vx += fx * dt / bodies[j].mass;
            bodies[j].vy += fy * dt / bodies[j].mass;
            bodies[j].vz += fz * dt / bodies[j].mass;

            // Update the position of body j
            bodies[j].x += bodies[j].vx * dt;
            bodies[j].y += bodies[j].vy * dt;
            bodies[j].z += bodies[j].vz * dt;
        }
    }

    for (int i = 0; i < nbodies; i++) {
        printf("%d %.2f %.2f %.2f\n", i, bodies[i].x, bodies[i].y, bodies[i].z);
    }

    return 0;
}