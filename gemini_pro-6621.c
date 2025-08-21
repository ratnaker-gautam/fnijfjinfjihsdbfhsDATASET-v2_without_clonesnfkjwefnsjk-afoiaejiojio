//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant (N m^2 kg^-2)
#define M_EARTH 5.972e24 // Mass of the Earth (kg)
#define R_EARTH 6.371e6 // Radius of the Earth (m)

// Structure to represent a planet
typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double force = G * p1->mass * p2->mass / (r * r);
    double angle = atan2(dy, dx);
    p1->vx += force * cos(angle) / p1->mass;
    p1->vy += force * sin(angle) / p1->mass;
    p2->vx -= force * cos(angle) / p2->mass;
    p2->vy -= force * sin(angle) / p2->mass;
}

// Function to update the position and velocity of a planet
void update_planet(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main function
int main() {
    // Create two planets (Earth and a fictional planet called "Alpha")
    Planet earth = {M_EARTH, R_EARTH, 0, 0, 0, 0};
    Planet alpha = {1e24, 1e6, 1e11, 0, 0, 1e3};

    // Set the time step (dt)
    double dt = 1000; // 1000 seconds

    // Simulate the physics for a number of time steps (n)
    int n = 10000;

    // Loop over the time steps
    for (int i = 0; i < n; i++) {
        // Calculate the gravitational force between the two planets
        calculate_force(&earth, &alpha);

        // Update the position and velocity of the two planets
        update_planet(&earth, dt);
        update_planet(&alpha, dt);

        // Print the position and velocity of the two planets to the console
        printf("Earth: x = %e, y = %e, vx = %e, vy = %e\n", earth.x, earth.y, earth.vx, earth.vy);
        printf("Alpha: x = %e, y = %e, vx = %e, vy = %e\n", alpha.x, alpha.y, alpha.vx, alpha.vy);
    }

    return 0;
}