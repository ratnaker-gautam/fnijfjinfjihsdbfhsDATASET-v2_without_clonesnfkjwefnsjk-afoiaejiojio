//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x, y, z;
    double vx, vy, vz;
} body;

#define MAX_BODIES 1000
body bodies[MAX_BODIES];
int nbodies;

double dt = 0.01;
double G = 6.67408e-11;

void init_system() {
    nbodies = 0;

    // Add the sun
    body sun = {1.0, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    bodies[nbodies++] = sun;

    // Add the Earth
    body earth = {5.972e24, 1.5e11, 0.0, 0.0, 0.0, 30000, 0.0};
    bodies[nbodies++] = earth;

    // Add the Moon
    body moon = {7.348e22, 3.844e8, 0.0, 0.0, 0.0, 0, 1000};
    bodies[nbodies++] = moon;
}

void update_system() {
    for (int i = 0; i < nbodies; i++) {
        body *body1 = &bodies[i];

        // Calculate the force on this body
        double fx = 0, fy = 0, fz = 0;
        for (int j = 0; j < nbodies; j++) {
            if (i == j) continue;

            body *body2 = &bodies[j];

            // Calculate the distance between the two bodies
            double dx = body2->x - body1->x;
            double dy = body2->y - body1->y;
            double dz = body2->z - body1->z;
            double r = sqrt(dx*dx + dy*dy + dz*dz);

            // Calculate the force between the two bodies
            double f = G * body1->mass * body2->mass / (r*r);

            // Add the force to the first body
            fx += f * dx / r;
            fy += f * dy / r;
            fz += f * dz / r;
        }

        // Update the velocity of this body
        body1->vx += fx * dt / body1->mass;
        body1->vy += fy * dt / body1->mass;
        body1->vz += fz * dt / body1->mass;

        // Update the position of this body
        body1->x += body1->vx * dt;
        body1->y += body1->vy * dt;
        body1->z += body1->vz * dt;
    }
}

void print_system() {
    printf("Time: %f\n", dt * nbodies);
    for (int i = 0; i < nbodies; i++) {
        body *body = &bodies[i];
        printf("Body %d: mass = %f, x = %f, y = %f, z = %f, vx = %f, vy = %f, vz = %f\n",
               i, body->mass, body->x, body->y, body->z, body->vx, body->vy, body->vz);
    }
}

int main() {
    init_system();

    for (int i = 0; i < 1000; i++) {
        update_system();

        if (i % 100 == 0) {
            print_system();
        }
    }

    return 0;
}