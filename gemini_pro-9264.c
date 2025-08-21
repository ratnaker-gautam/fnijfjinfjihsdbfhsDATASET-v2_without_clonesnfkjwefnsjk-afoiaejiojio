//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (N m^2 kg^-2)

typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double position[3]; // Position (m)
    double velocity[3]; // Velocity (m/s)
} Body;

Body bodies[] = {
    {1.989e30, 6.963e8, {0, 0, 0}, {0, 0, 0}}, // Sun
    {5.972e24, 6.371e6, {0, -1.5e11, 0}, {0, 29.783e3, 0}}, // Earth
    {0.330e24, 2.44e6, {1.5e11, 0, 0}, {24.13e3, 0, 0}}, // Mars
    {1.899e27, 7.149e7, {0, 1.4e11, 0}, {0, 13.07e3, 0}}, // Jupiter
    {5.685e26, 6.027e7, {0, -2.8e11, 0}, {0, 9.68e3, 0}}, // Saturn
    {8.683e25, 2.536e7, {0, -4.5e11, 0}, {0, 6.8e3, 0}}, // Uranus
    {1.024e26, 2.477e7, {0, -6.1e11, 0}, {0, 5.43e3, 0}} // Neptune
};

const int num_bodies = sizeof(bodies) / sizeof(Body);

void calculate_forces(Body* bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            double dx = bodies[j].position[0] - bodies[i].position[0];
            double dy = bodies[j].position[1] - bodies[i].position[1];
            double dz = bodies[j].position[2] - bodies[i].position[2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the force between the two bodies
            double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);

            // Calculate the unit vector in the direction of the force
            double unit_vector[3] = {dx / distance, dy / distance, dz / distance};

            // Apply the force to each body
            bodies[i].velocity[0] += force * unit_vector[0] / bodies[i].mass;
            bodies[i].velocity[1] += force * unit_vector[1] / bodies[i].mass;
            bodies[i].velocity[2] += force * unit_vector[2] / bodies[i].mass;

            bodies[j].velocity[0] -= force * unit_vector[0] / bodies[j].mass;
            bodies[j].velocity[1] -= force * unit_vector[1] / bodies[j].mass;
            bodies[j].velocity[2] -= force * unit_vector[2] / bodies[j].mass;
        }
    }
}

void update_positions(Body* bodies, int num_bodies, double dt) {
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].position[0] += bodies[i].velocity[0] * dt;
        bodies[i].position[1] += bodies[i].velocity[1] * dt;
        bodies[i].position[2] += bodies[i].velocity[2] * dt;
    }
}

int main() {
    // Set the initial time
    double t = 0;

    // Set the time step
    double dt = 1e3;

    // Run the simulation for 10000 time steps
    for (int i = 0; i < 10000; i++) {
        // Calculate the forces between the bodies
        calculate_forces(bodies, num_bodies);

        // Update the positions of the bodies
        update_positions(bodies, num_bodies, dt);

        // Update the time
        t += dt;

        // Print the positions of the bodies
        for (int j = 0; j < num_bodies; j++) {
            printf("Body %d: (%.2e, %.2e, %.2e)\n", j, bodies[j].position[0], bodies[j].position[1], bodies[j].position[2]);
        }

        printf("\n");
    }

    return 0;
}