//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: rigorous
#include <stdio.h>
#include <math.h>

#define G 6.67430e-11 // Gravitational constant
#define NUM_BODIES 5  // Number of bodies in the simulation

typedef struct {
    double mass;      // Mass of the body in kg
    double pos[3];    // Position of the body in meters (x, y, z)
    double vel[3];    // Velocity of the body in m/s (vx, vy, vz)
} Body;

void initializeBodies(Body bodies[]) {
    bodies[0].mass = 5.972e24; // Earth
    bodies[0].pos[0] = 0;
    bodies[0].pos[1] = 0;
    bodies[0].pos[2] = 0;
    bodies[0].vel[0] = 0;
    bodies[0].vel[1] = 0;
    bodies[0].vel[2] = 0;

    bodies[1].mass = 7.348e22; // Moon
    bodies[1].pos[0] = 384400000; // 384,400 km from Earth
    bodies[1].pos[1] = 0;
    bodies[1].pos[2] = 0;
    bodies[1].vel[0] = 0;
    bodies[1].vel[1] = 1022; // Orbital speed
    bodies[1].vel[2] = 0;

    bodies[2].mass = 1.989e30; // Sun
    bodies[2].pos[0] = 149600000000; // 149.6 million km from Earth
    bodies[2].pos[1] = 0;
    bodies[2].pos[2] = 0;
    bodies[2].vel[0] = 0;
    bodies[2].vel[1] = 29780; // Earth's orbital speed around the Sun
    bodies[2].vel[2] = 0;

    bodies[3].mass = 0.64171e24; // Mars
    bodies[3].pos[0] = 227940000000; // Distance from Sun
    bodies[3].pos[1] = 0;
    bodies[3].pos[2] = 0;
    bodies[3].vel[0] = 0;
    bodies[3].vel[1] = 24077; // Orbital speed
    bodies[3].vel[2] = 0;

    bodies[4].mass = 0.330e24; // Mercury
    bodies[4].pos[0] = 57910000000; // Distance from Sun
    bodies[4].pos[1] = 0;
    bodies[4].pos[2] = 0;
    bodies[4].vel[0] = 0;
    bodies[4].vel[1] = 47870; // Orbital speed
    bodies[4].vel[2] = 0;
}

void updatePosition(Body *body, double dt) {
    for (int i = 0; i < 3; i++) {
        body->pos[i] += body->vel[i] * dt;
    }
}

double calculateDistance(Body *a, Body *b) {
    return sqrt(pow(b->pos[0] - a->pos[0], 2) + 
                pow(b->pos[1] - a->pos[1], 2) + 
                pow(b->pos[2] - a->pos[2], 2));
}

void updateVelocity(Body *bodies, double dt) {
    double forces[NUM_BODIES][3] = {0}; // Net forces on each body

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int j = 0; j < NUM_BODIES; j++) {
            if (i != j) {
                double distance = calculateDistance(&bodies[i], &bodies[j]);
                double forceMagnitude = (G * bodies[i].mass * bodies[j].mass) / (distance * distance);
                for (int k = 0; k < 3; k++) {
                    forces[i][k] += forceMagnitude * (bodies[j].pos[k] - bodies[i].pos[k]) / distance;
                }
            }
        }
    }

    for (int i = 0; i < NUM_BODIES; i++) {
        for (int k = 0; k < 3; k++) {
            bodies[i].vel[k] += (forces[i][k] / bodies[i].mass) * dt;
        }
    }
}

void simulate(double totalTime, double dt) {
    Body bodies[NUM_BODIES];
    initializeBodies(bodies);

    for (double t = 0; t < totalTime; t += dt) {
        updateVelocity(bodies, dt);
        for (int i = 0; i < NUM_BODIES; i++) {
            updatePosition(&bodies[i], dt);
        }

        // Output the positions of the bodies at each time step
        printf("Time: %.2f seconds\n", t);
        for (int i = 0; i < NUM_BODIES; i++) {
            printf("Body %d: Position (%e, %e, %e)\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
        }
        printf("\n");
    }
}

int main() {
    double totalTime = 10000000; // Total simulation time in seconds
    double dt = 1000; // Time step in seconds

    simulate(totalTime, dt);
    return 0;
}