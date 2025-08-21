//GPT-4o-mini DATASET v1.0 Category: Physics simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1.0 // Time delta in seconds
#define NUM_BODIES 2   // Number of celestial bodies

typedef struct {
    double mass; // Mass of the body in kg
    double pos[3]; // Position in 3D space (x, y, z)
    double vel[3]; // Velocity in 3D space (vx, vy, vz)
} Body;

void init_body(Body *body, double mass, double x, double y, double z, double vx, double vy, double vz) {
    body->mass = mass;
    body->pos[0] = x;
    body->pos[1] = y;
    body->pos[2] = z;
    body->vel[0] = vx;
    body->vel[1] = vy;
    body->vel[2] = vz;
}

void print_position(const Body *body) {
    printf("Position: (%.2f, %.2f, %.2f) | Velocity: (%.2f, %.2f, %.2f)\n",
           body->pos[0], body->pos[1], body->pos[2],
           body->vel[0], body->vel[1], body->vel[2]);
}

void update_velocity(Body *body, const Body *other) {
    double r[3], distance, force_magnitude;
    for (int i = 0; i < 3; i++) {
        r[i] = other->pos[i] - body->pos[i];
    }

    distance = sqrt(r[0] * r[0] + r[1] * r[1] + r[2] * r[2]);
    
    // Calculate gravitational force (F = G * m1 * m2 / r^2)
    force_magnitude = G * body->mass * other->mass / (distance * distance);
    
    // Update velocity based on force and mass (a = F/m, v = v + a*t)
    for (int i = 0; i < 3; i++) {
        double acceleration = force_magnitude / body->mass * (r[i] / distance); // Direction normalized
        body->vel[i] += acceleration * TIME_STEP;
    }
}

void update_position(Body *body) {
    for (int i = 0; i < 3; i++) {
        body->pos[i] += body->vel[i] * TIME_STEP;
    }
}

int main() {
    Body bodies[NUM_BODIES];

    // Initialize two bodies: Earth and Moon
    init_body(&bodies[0], 5.972e24, 0.0, 0.0, 0.0, 0.0, 0.0, 0.0); // Earth
    init_body(&bodies[1], 7.34767309e22, 384400000.0, 0.0, 0.0, 0.0, 1022.0, 0.0); // Moon

    const int steps = 100; // Number of simulation steps
    for (int i = 0; i < steps; i++) {
        printf("Step %d:\n", i);
        print_position(&bodies[0]);
        print_position(&bodies[1]);

        // Compute gravitational interaction
        for (int j = 0; j < NUM_BODIES; j++) {
            for (int k = 0; k < NUM_BODIES; k++) {
                if (j != k) {
                    update_velocity(&bodies[j], &bodies[k]);
                }
            }
        }

        // Update positions
        for (int j = 0; j < NUM_BODIES; j++) {
            update_position(&bodies[j]);
        }

        usleep(500000); // Sleep for half a second for better visualization
    }

    return 0;
}