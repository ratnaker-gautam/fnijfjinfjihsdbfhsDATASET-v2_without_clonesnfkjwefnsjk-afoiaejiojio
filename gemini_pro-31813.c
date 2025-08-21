//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define DT 1e3 // Timestep (s)
#define N_BODIES 10 // Number of bodies

typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double position[3]; // Position (m)
    double velocity[3]; // Velocity (m/s)
} Body;

Body bodies[N_BODIES];

void initialize_bodies() {
    // Initialize the Sun
    bodies[0].mass = 1.989e30; // Solar mass (kg)
    bodies[0].radius = 6.96e8; // Solar radius (m)
    bodies[0].position[0] = 0; // Position (m)
    bodies[0].position[1] = 0; // Position (m)
    bodies[0].position[2] = 0; // Position (m)
    bodies[0].velocity[0] = 0; // Velocity (m/s)
    bodies[0].velocity[1] = 0; // Velocity (m/s)
    bodies[0].velocity[2] = 0; // Velocity (m/s)

    // Initialize the planets
    for (int i = 1; i < N_BODIES; i++) {
        bodies[i].mass = 5.972e24; // Earth mass (kg)
        bodies[i].radius = 6.371e6; // Earth radius (m)
        bodies[i].position[0] = 1.5e11 * i; // Position (m)
        bodies[i].position[1] = 0; // Position (m)
        bodies[i].position[2] = 0; // Position (m)
        bodies[i].velocity[0] = 0; // Velocity (m/s)
        bodies[i].velocity[1] = 2e4 * i; // Velocity (m/s)
        bodies[i].velocity[2] = 0; // Velocity (m/s)
    }
}

void calculate_forces() {
    for (int i = 0; i < N_BODIES; i++) {
        for (int j = i + 1; j < N_BODIES; j++) {
            // Calculate the distance between the bodies
            double dx = bodies[i].position[0] - bodies[j].position[0];
            double dy = bodies[i].position[1] - bodies[j].position[1];
            double dz = bodies[i].position[2] - bodies[j].position[2];
            double distance = sqrt(dx * dx + dy * dy + dz * dz);

            // Calculate the force between the bodies
            double force = G * bodies[i].mass * bodies[j].mass / (distance * distance);

            // Calculate the direction of the force
            double unit_vector[3] = {dx / distance, dy / distance, dz / distance};

            // Apply the force to the bodies
            bodies[i].velocity[0] -= force * unit_vector[0] * DT / bodies[i].mass;
            bodies[i].velocity[1] -= force * unit_vector[1] * DT / bodies[i].mass;
            bodies[i].velocity[2] -= force * unit_vector[2] * DT / bodies[i].mass;
            bodies[j].velocity[0] += force * unit_vector[0] * DT / bodies[j].mass;
            bodies[j].velocity[1] += force * unit_vector[1] * DT / bodies[j].mass;
            bodies[j].velocity[2] += force * unit_vector[2] * DT / bodies[j].mass;
        }
    }
}

void update_positions() {
    for (int i = 0; i < N_BODIES; i++) {
        // Update the position of the body
        bodies[i].position[0] += bodies[i].velocity[0] * DT;
        bodies[i].position[1] += bodies[i].velocity[1] * DT;
        bodies[i].position[2] += bodies[i].velocity[2] * DT;
    }
}

void print_positions() {
    for (int i = 0; i < N_BODIES; i++) {
        printf("Body %d: (%.2f, %.2f, %.2f)\n", i, bodies[i].position[0], bodies[i].position[1], bodies[i].position[2]);
    }
}

int main() {
    // Initialize the bodies
    initialize_bodies();

    // Run the simulation
    for (int i = 0; i < 1000; i++) {
        // Calculate the forces between the bodies
        calculate_forces();

        // Update the positions of the bodies
        update_positions();

        // Print the positions of the bodies
        print_positions();
    }

    return 0;
}