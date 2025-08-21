//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define M_EARTH 5.972e24 // Mass of the Earth
#define R_EARTH 6.371e6 // Radius of the Earth

// Structures
typedef struct {
    double x;
    double y;
    double z;
} Vector3;

typedef struct {
    double mass;
    Vector3 position;
    Vector3 velocity;
} Body;

// Functions
double distance(Body *a, Body *b) {
    return sqrt(pow(a->position.x - b->position.x, 2) + pow(a->position.y - b->position.y, 2) + pow(a->position.z - b->position.z, 2));
}

Vector3 force(Body *a, Body *b) {
    Vector3 r = {b->position.x - a->position.x, b->position.y - a->position.y, b->position.z - a->position.z};
    double r_mag = distance(a, b);
    return (Vector3) {G * a->mass * b->mass * r.x / pow(r_mag, 3), G * a->mass * b->mass * r.y / pow(r_mag, 3), G * a->mass * b->mass * r.z / pow(r_mag, 3)};
}

void update_velocity(Body *a, Vector3 f, double dt) {
    a->velocity.x += f.x * dt / a->mass;
    a->velocity.y += f.y * dt / a->mass;
    a->velocity.z += f.z * dt / a->mass;
}

void update_position(Body *a, double dt) {
    a->position.x += a->velocity.x * dt;
    a->position.y += a->velocity.y * dt;
    a->position.z += a->velocity.z * dt;
}

int main() {
    // Initialize the Earth
    Body earth = {M_EARTH, {0, 0, 0}, {0, 0, 0}};

    // Initialize the moon
    Body moon = {7.348e22, {R_EARTH + 3.844e8, 0, 0}, {0, 1022, 0}};

    // Simulation parameters
    double dt = 3600; // 1 hour
    int num_steps = 10000;

    // Main simulation loop
    for (int i = 0; i < num_steps; i++) {
        // Calculate the force on the moon
        Vector3 f = force(&earth, &moon);

        // Update the moon's velocity
        update_velocity(&moon, f, dt);

        // Update the moon's position
        update_position(&moon, dt);

        // Print the moon's position
        printf("Moon's position: (%.2f, %.2f, %.2f)\n", moon.position.x, moon.position.y, moon.position.z);
    }

    return 0;
}