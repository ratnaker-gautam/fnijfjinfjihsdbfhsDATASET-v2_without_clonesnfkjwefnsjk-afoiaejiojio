//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define PI 3.14159265358979323846
#define TIME_STEP 0.01 // seconds
#define NUM_BODIES 5 // Number of celestial bodies

typedef struct {
    double mass; // Mass of the body in kg
    double pos[3]; // Position of the body in meters (x, y, z)
    double vel[3]; // Velocity of the body in m/s (vx, vy, vz)
} Body;

void init_bodies(Body bodies[]) {
    // Initialize positions and velocities of celestial bodies
    bodies[0] = (Body){1.989e30, {0, 0, 0}, {0, 0, 0}}; // Sun
    bodies[1] = (Body){5.972e24, {1.496e11, 0, 0}, {0, 29780, 0}}; // Earth
    bodies[2] = (Body){7.348e22, {1.496e11 + 384400e3, 0, 0}, {0, 29780 + 1022, 0}}; // Moon
    bodies[3] = (Body){6.4171e23, {2.279e11, 0, 0}, {0, 24077, 0}}; // Mars
    bodies[4] = (Body){1.898e27, {7.785e11, 0, 0}, {0, 13070, 0}}; // Jupiter
}

void compute_gravitational_forces(Body bodies[], double forces[][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        forces[i][0] = 0;
        forces[i][1] = 0;
        forces[i][2] = 0;

        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double dx = bodies[j].pos[0] - bodies[i].pos[0];
                double dy = bodies[j].pos[1] - bodies[i].pos[1];
                double dz = bodies[j].pos[2] - bodies[i].pos[2];
                double r = sqrt(dx * dx + dy * dy + dz * dz);
                double force = (G * bodies[i].mass * bodies[j].mass) / (r * r);

                forces[i][0] += force * (dx / r);
                forces[i][1] += force * (dy / r);
                forces[i][2] += force * (dz / r);
            }
        }
    }
}

void update_bodies(Body bodies[], double forces[][3]) {
    for (int i = 0; i < NUM_BODIES; i++) {
        bodies[i].vel[0] += (forces[i][0] / bodies[i].mass) * TIME_STEP;
        bodies[i].vel[1] += (forces[i][1] / bodies[i].mass) * TIME_STEP;
        bodies[i].vel[2] += (forces[i][2] / bodies[i].mass) * TIME_STEP;

        bodies[i].pos[0] += bodies[i].vel[0] * TIME_STEP;
        bodies[i].pos[1] += bodies[i].vel[1] * TIME_STEP;
        bodies[i].pos[2] += bodies[i].vel[2] * TIME_STEP;
    }
}

void print_bodies(const Body bodies[]) {
    printf("Body\t\tPosition (m)\t\t\tVelocity (m/s)\n");
    for (int i = 0; i < NUM_BODIES; i++) {
        printf("%d:\t\t[%e, %e, %e]\t[%e, %e, %e]\n", 
               i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2],
               bodies[i].vel[0], bodies[i].vel[1], bodies[i].vel[2]);
    }
    printf("\n");
}

int main() {
    Body bodies[NUM_BODIES];
    double forces[NUM_BODIES][3];

    init_bodies(bodies);

    // Simulate for 1 year (in seconds)
    for (int step = 0; step < 365 * 24 * 3600 / TIME_STEP; step++) {
        compute_gravitational_forces(bodies, forces);
        update_bodies(bodies, forces);
        
        // Print state every 1000 steps for clarity
        if (step % 1000 == 0) {
            printf("Step: %d\n", step);
            print_bodies(bodies);
        }
    }

    printf("Final positions after simulation:\n");
    print_bodies(bodies);

    return 0;
}