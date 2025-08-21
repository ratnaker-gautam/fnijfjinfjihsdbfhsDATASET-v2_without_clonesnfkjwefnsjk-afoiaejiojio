//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.67408e-11 // Gravitational constant in N*(m^2)/(kg^2)

typedef struct {
    double mass; // Mass in kg
    double radius; // Radius in m
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double vx; // X-velocity in m/s
    double vy; // Y-velocity in m/s
} Body;

// Initialize the bodies in the solar system
Body bodies[] = {
    {1.989e30, 6.96e8, 0, 0, 0, 0}, // Sun
    {5.972e24, 6.37e6, 1.496e11, 0, 29780, 0}, // Mercury
    {7.349e22, 6.05e6, 2.279e11, 0, 35020, 0}, // Venus
    {5.972e24, 6.37e6, 1.521e11, 0, 29920, 0}, // Earth
    {6.419e23, 3.39e6, 2.486e11, 0, 24130, 0}, // Mars
    {1.899e27, 7.15e7, 7.786e11, 0, 13070, 0}, // Jupiter
    {5.685e26, 6.03e7, 1.434e12, 0, 9670, 0}, // Saturn
    {8.683e25, 2.54e7, 2.871e12, 0, 6800, 0}, // Uranus
    {1.024e26, 2.47e7, 4.498e12, 0, 5430, 0}, // Neptune
    {1.303e22, 1.16e6, 5.913e12, 0, 4740, 0}, // Pluto
};

// Calculate the gravitational force between two bodies
double gravitational_force(Body *body1, Body *body2) {
    double dx = body2->x - body1->x;
    double dy = body2->y - body1->y;
    double distance = sqrt(dx * dx + dy * dy);
    return (G * body1->mass * body2->mass) / (distance * distance);
}

// Update the position and velocity of a body
void update_body(Body *body, double dt) {
    // Calculate the net force on the body
    double fx = 0;
    double fy = 0;
    for (int i = 0; i < sizeof(bodies) / sizeof(Body); i++) {
        if (body == &bodies[i]) continue;
        double force = gravitational_force(body, &bodies[i]);
        double dx = bodies[i].x - body->x;
        double dy = bodies[i].y - body->y;
        fx += force * dx / sqrt(dx * dx + dy * dy);
        fy += force * dy / sqrt(dx * dx + dy * dy);
    }

    // Update the body's position
    body->x += body->vx * dt;
    body->y += body->vy * dt;

    // Update the body's velocity
    body->vx += fx / body->mass * dt;
    body->vy += fy / body->mass * dt;
}

// Main simulation loop
int main() {
    // Initialize the simulation time
    double time = 0;
    double dt = 3600; // 1 hour in seconds

    // Run the simulation for 1 year
    while (time < 365 * 24 * 3600) {
        // Update the position and velocity of each body
        for (int i = 0; i < sizeof(bodies) / sizeof(Body); i++) {
            update_body(&bodies[i], dt);
        }

        // Print the position of each body
        for (int i = 0; i < sizeof(bodies) / sizeof(Body); i++) {
            printf("Body %d: (%f, %f)\n", i + 1, bodies[i].x, bodies[i].y);
        }

        // Increment the simulation time
        time += dt;
    }

    return 0;
}