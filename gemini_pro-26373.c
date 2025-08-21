//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846
#define G 6.67408e-11 // Gravitational constant in N (m/kg)^2

// Structure to represent a planet
typedef struct {
    double mass; // Mass in kg
    double radius; // Radius in m
    double x; // X-coordinate in m
    double y; // Y-coordinate in m
    double vx; // X-velocity in m/s
    double vy; // Y-velocity in m/s
} Planet;

// Function to calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2) {
    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double force = G * p1->mass * p2->mass / (distance * distance);

    // Calculate the direction of the force
    double angle = atan2(dy, dx);

    // Apply the force to the planets
    p1->vx -= force * cos(angle) / p1->mass;
    p1->vy -= force * sin(angle) / p1->mass;
    p2->vx += force * cos(angle) / p2->mass;
    p2->vy += force * sin(angle) / p2->mass;
}

// Function to update the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets, double dt) {
    // Loop over all pairs of planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            // Calculate the gravitational force between the two planets
            calculate_force(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Function to draw the planets
void draw_planets(Planet *planets, int num_planets) {
    // Clear the screen
    printf("\033[2J");
    printf("\033[0;0H");

    // Draw the planets
    for (int i = 0; i < num_planets; i++) {
        // Calculate the screen coordinates of the planet
        int x = (int) (planets[i].x / 1000) + 40;
        int y = (int) (planets[i].y / 1000) + 10;

        // Draw the planet as a circle
        printf("\033[%d;%dH@", y, x);
    }

    // Flush the output buffer
    fflush(stdout);
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.989e30, 6.371e6, 0, 0, 0, 0}, // Sun
        {5.972e24, 6.378e6, 1.5e11, 0, 0, 30000}, // Earth
        {7.348e22, 3.397e6, 4.4e11, 0, 0, 24000}, // Mars
        {1.898e27, 6.991e7, 7.78e11, 0, 0, 13000}, // Jupiter
        {5.685e26, 6.027e7, 1.43e12, 0, 0, 9000}, // Saturn
        {8.683e25, 2.536e7, 2.87e12, 0, 0, 6000}, // Uranus
        {1.024e26, 2.477e7, 4.5e12, 0, 0, 5000}, // Neptune
    };

    // Set the number of planets
    int num_planets = sizeof(planets) / sizeof(Planet);

    // Set the time step
    double dt = 600; // 10 minutes

    // Run the simulation for a number of time steps
    for (int i = 0; i < 10000; i++) {
        // Update the planets
        update_planets(planets, num_planets, dt);

        // Draw the planets
        draw_planets(planets, num_planets);
    }

    return 0;
}