//Gemma-7B DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant in Nm^2/kg^2

// Define a structure to represent a celestial body
typedef struct Body {
    double mass; // Mass of the body in kg
    double x; // Position of the body in meters
    double y; // Position of the body in meters
    double z; // Position of the body in meters
    double vx; // Velocity of the body in m/s
    double vy; // Velocity of the body in m/s
    double vz; // Velocity of the body in m/s
} Body;

// Calculate the force of gravity between two bodies
double force(Body *a, Body *b) {
    double dx = b->x - a->x;
    double dy = b->y - a->y;
    double dz = b->z - a->z;
    double distance = sqrt(dx * dx + dy * dy + dz * dz);
    return G * a->mass * b->mass / distance * distance;
}

int main() {
    // Create two celestial bodies
    Body body1 = {
        .mass = 1e3,
        .x = 0,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    Body body2 = {
        .mass = 1e-3,
        .x = 1e2,
        .y = 0,
        .z = 0,
        .vx = 0,
        .vy = 0,
        .vz = 0
    };

    // Calculate the force of gravity between the two bodies
    double force_magnitude = force(&body1, &body2);

    // Print the force of gravity
    printf("The force of gravity between the two bodies is: %f N", force_magnitude);

    return 0;
}