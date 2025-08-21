//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: high level of detail
#include <stdio.h>
#include <math.h>

#define G 6.67408e-11 // Gravitational constant (m^3 kg^-1 s^-2)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define R_EARTH 6.371e6 // Radius of the Earth (m)

// Structure to represent a body
typedef struct {
    double mass; // Mass (kg)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Body;

// Function to calculate the gravitational force between two bodies
void calculate_force(Body *body1, Body *body2) {
    // Calculate the distance between the bodies
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double force = G * body1->mass * body2->mass / (distance * distance);

    // Calculate the direction of the force
    double angle = atan2(dy, dx);

    // Apply the force to the bodies
    body1->vx -= force * cos(angle) / body1->mass;
    body1->vy -= force * sin(angle) / body1->mass;
    body2->vx += force * cos(angle) / body2->mass;
    body2->vy += force * sin(angle) / body2->mass;
}

// Function to update the positions and velocities of the bodies
void update_bodies(Body *bodies, int num_bodies, double dt) {
    // Update the positions
    for (int i = 0; i < num_bodies; i++) {
        bodies[i].x += bodies[i].vx * dt;
        bodies[i].y += bodies[i].vy * dt;
    }

    // Update the velocities
    for (int i = 0; i < num_bodies; i++) {
        for (int j = i + 1; j < num_bodies; j++) {
            calculate_force(&bodies[i], &bodies[j]);
        }
    }
}

// Function to print the positions and velocities of the bodies
void print_bodies(Body *bodies, int num_bodies) {
    for (int i = 0; i < num_bodies; i++) {
        printf("Body %d: (%.2f, %.2f) (%.2f, %.2f)\n", i, bodies[i].x, bodies[i].y, bodies[i].vx, bodies[i].vy);
    }
}

int main() {
    // Initialize the bodies
    Body bodies[] = {
        {1.0, 0.0, 0.0, 0.0, 0.0},  // Sun
        {0.000003003, 5.79e10, 0.0, 0.0, 1.2e4}, // Earth
        {0.0000000000000345, 1.5e12, 0.0, 0.0, 2.4e4}, // Mars
    };

    // Set the number of bodies
    int num_bodies = sizeof(bodies) / sizeof(Body);

    // Set the time step
    double dt = 1000.0; // seconds

    // Set the simulation time
    double t = 0.0;

    // Run the simulation
    while (t < 31557600.0) { // 1 year
        // Update the bodies
        update_bodies(bodies, num_bodies, dt);

        // Print the bodies
        print_bodies(bodies, num_bodies);

        // Increment the time
        t += dt;
    }

    return 0;
}