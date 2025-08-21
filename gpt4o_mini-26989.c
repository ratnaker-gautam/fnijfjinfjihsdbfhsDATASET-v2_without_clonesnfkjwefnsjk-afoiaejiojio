//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define G 6.67430e-11 // gravitational constant
#define PI 3.14159265358979323846
#define TIMESTEP 0.01 // seconds

typedef struct {
    double mass;      // Mass of the planet
    double pos[3];    // Position (x, y, z)
    double vel[3];    // Velocity (vx, vy, vz)
} Planet;

void initialize_planet(Planet *p, double mass, double x, double y, double z, double vx, double vy, double vz) {
    p->mass = mass;
    p->pos[0] = x;
    p->pos[1] = y;
    p->pos[2] = z;
    p->vel[0] = vx;
    p->vel[1] = vy;
    p->vel[2] = vz;
}

void calculate_gravitational_force(Planet *a, Planet *b, double *force) {
    double dist[3];
    double distance, magnitude;

    dist[0] = b->pos[0] - a->pos[0];
    dist[1] = b->pos[1] - a->pos[1];
    dist[2] = b->pos[2] - a->pos[2];
    
    distance = sqrt(dist[0] * dist[0] + dist[1] * dist[1] + dist[2] * dist[2]);

    if (distance == 0) {
        force[0] = force[1] = force[2] = 0;
        return;
    }

    magnitude = (G * a->mass * b->mass) / (distance * distance);

    force[0] = magnitude * (dist[0] / distance);
    force[1] = magnitude * (dist[1] / distance);
    force[2] = magnitude * (dist[2] / distance);
}

void update_position(Planet *p) {
    p->pos[0] += p->vel[0] * TIMESTEP;
    p->pos[1] += p->vel[1] * TIMESTEP;
    p->pos[2] += p->vel[2] * TIMESTEP;
}

void update_velocity(Planet *p, double *force) {
    double ax, ay, az;

    ax = force[0] / p->mass;
    ay = force[1] / p->mass;
    az = force[2] / p->mass;

    p->vel[0] += ax * TIMESTEP;
    p->vel[1] += ay * TIMESTEP;
    p->vel[2] += az * TIMESTEP;
}

void simulate_gravity(Planet *p1, Planet *p2, int iterations) {
    int i;
    double force[3];

    for (i = 0; i < iterations; i++) {
        calculate_gravitational_force(p1, p2, force);

        update_velocity(p1, force);
        update_velocity(p2, (double[]){-force[0], -force[1], -force[2]});
      
        update_position(p1);
        update_position(p2);

        printf("Time: %.2f sec\n", i * TIMESTEP);
        printf("Planet 1 - Pos: (%.2f, %.2f, %.2f), Vel: (%.2f, %.2f, %.2f)\n",
               p1->pos[0], p1->pos[1], p1->pos[2], p1->vel[0], p1->vel[1], p1->vel[2]);
        printf("Planet 2 - Pos: (%.2f, %.2f, %.2f), Vel: (%.2f, %.2f, %.2f)\n\n",
               p2->pos[0], p2->pos[1], p2->pos[2], p2->vel[0], p2->vel[1], p2->vel[2]);
    }
}

int main() {
    Planet earth, moon;
    
    initialize_planet(&earth, 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0); // Earth
    initialize_planet(&moon, 7.34767309e22, 384400000.0, 0.0, 0.0, 0.0, 1.022, 0.0); // Moon
    
    int iterations = 100;
    
    simulate_gravity(&earth, &moon, iterations);
    
    return 0;
}