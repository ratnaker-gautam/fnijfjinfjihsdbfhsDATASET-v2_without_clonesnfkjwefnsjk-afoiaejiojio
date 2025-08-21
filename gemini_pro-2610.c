//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 / kg^2)
#define dt 1000 // Time step (s)
#define nbodies 9 // Number of bodies in the simulation

// Structure to represent a celestial body
typedef struct {
    double mass; // Mass (kg)
    double pos[3]; // Position (m)
    double vel[3]; // Velocity (m/s)
} body;

// Initialize the bodies in the solar system
body bodies[nbodies] = {
    {1.989e30, {0, 0, 0}}, // Sun
    {5.972e24, {0, 0, -1.47e11}}, // Mercury
    {2.439e21, {0, 0, -2.23e11}}, // Venus
    {5.972e24, {0, 0, -3.31e11}}, // Earth
    {6.417e23, {0, 0, -4.13e11}}, // Mars
    {1.899e27, {0, 0, -7.78e11}}, // Jupiter
    {5.685e26, {0, 0, -1.43e12}}, // Saturn
    {8.683e25, {0, 0, -2.88e12}}, // Uranus
    {1.024e26, {0, 0, -4.49e12}}, // Neptune
};

// Calculate the force between two bodies
void calc_force(body *b1, body *b2) {
    double dx = b2->pos[0] - b1->pos[0];
    double dy = b2->pos[1] - b1->pos[1];
    double dz = b2->pos[2] - b1->pos[2];
    double dist = sqrt(dx * dx + dy * dy + dz * dz);
    double force = G * b1->mass * b2->mass / (dist * dist);
    b1->vel[0] += force * dx / dist / b1->mass * dt;
    b1->vel[1] += force * dy / dist / b1->mass * dt;
    b1->vel[2] += force * dz / dist / b1->mass * dt;
}

// Update the positions and velocities of the bodies
void update_bodies() {
    for (int i = 0; i < nbodies; i++) {
        for (int j = i + 1; j < nbodies; j++) {
            calc_force(&bodies[i], &bodies[j]);
        }
        bodies[i].pos[0] += bodies[i].vel[0] * dt;
        bodies[i].pos[1] += bodies[i].vel[1] * dt;
        bodies[i].pos[2] += bodies[i].vel[2] * dt;
    }
}

// Print the positions of the bodies
void print_bodies() {
    for (int i = 0; i < nbodies; i++) {
        printf("Body %d: %.2f, %.2f, %.2f\n", i, bodies[i].pos[0], bodies[i].pos[1], bodies[i].pos[2]);
    }
}

// Main function
int main() {
    // Simulate the solar system for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        update_bodies();
    }

    // Print the final positions of the bodies
    print_bodies();

    return 0;
}