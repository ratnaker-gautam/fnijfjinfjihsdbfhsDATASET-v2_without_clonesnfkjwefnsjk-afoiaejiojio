//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define TIMESTEP 0.01 // Time step for simulation
#define MAX_BODIES 100

typedef struct {
    double mass; // Mass of the celestial body
    double pos[3]; // Position of the body (x,y,z)
    double vel[3]; // Velocity of the body (vx,vy,vz)
} Body;

void initialize_body(Body *body, double mass, double x, double y, double z, double vx, double vy, double vz) {
    body->mass = mass;
    body->pos[0] = x;
    body->pos[1] = y;
    body->pos[2] = z;
    body->vel[0] = vx;
    body->vel[1] = vy;
    body->vel[2] = vz;
}

void compute_gravitational_force(Body *b1, Body *b2, double *force) {
    double r[3];
    double distance, force_magnitude;

    for (int i = 0; i < 3; i++) {
        r[i] = b2->pos[i] - b1->pos[i];
    }
    distance = sqrt(r[0]*r[0] + r[1]*r[1] + r[2]*r[2]);
    
    if (distance == 0) {
        force[0] = force[1] = force[2] = 0;
        return; // Prevent division by zero
    }

    force_magnitude = (G * b1->mass * b2->mass) / (distance * distance);
    for (int i = 0; i < 3; i++) {
        force[i] = force_magnitude * (r[i] / distance);
    }
}

void update_body(Body *body, double *force, double timestep) {
    double ax, ay, az;

    ax = force[0] / body->mass;
    ay = force[1] / body->mass;
    az = force[2] / body->mass;

    for (int i = 0; i < 3; i++) {
        body->vel[i] += (i == 0 ? ax : (i == 1 ? ay : az)) * timestep;
        body->pos[i] += body->vel[i] * timestep;
    }
}

void simulate(Body *bodies, int num_bodies, double total_time) {
    double force[3];

    for (double time = 0; time < total_time; time += TIMESTEP) {
        for (int i = 0; i < num_bodies; i++) {
            force[0] = force[1] = force[2] = 0.0; // Reset force for the body i
            for (int j = 0; j < num_bodies; j++) {
                if (i != j) { // Avoid self-interaction
                    double temp_force[3];
                    compute_gravitational_force(&bodies[i], &bodies[j], temp_force);
                    force[0] += temp_force[0];
                    force[1] += temp_force[1];
                    force[2] += temp_force[2];
                }
            }
            update_body(&bodies[i], force, TIMESTEP);
        }
    }
}

void print_positions(Body *bodies, int num_bodies) {
    printf("Positions after simulation:\n");
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d --> X: %f, Y: %f, Z: %f\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
    }
}

int main() {
    Body bodies[MAX_BODIES];
    int num_bodies = 2;

    initialize_body(&bodies[0], 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0); // Earth
    initialize_body(&bodies[1], 7.34767309e22, 384400000.0, 0.0, 0.0, 0.0, 1022.0, 0.0); // Moon

    double total_time = 3600; // Simulate for 1 hour
    simulate(bodies, num_bodies, total_time);
    print_positions(bodies, num_bodies);

    return 0;
}