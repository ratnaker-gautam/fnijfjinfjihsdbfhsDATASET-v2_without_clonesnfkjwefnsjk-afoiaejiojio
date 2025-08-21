//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the planet structure
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

// Define the gravity constant
const double G = 6.67408e-11;

// Initialize the planets
Planet planets[] = {
    {1.0, 0.0, 0.0, 0.0, 0.0},
    {0.1, 1.0, 0.0, 0.0, 0.0},
    {0.01, 0.0, 1.0, 0.0, 0.0}
};

// Update the positions and velocities of the planets
void update(double dt) {
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            // Calculate the force between the planets
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * planets[i].mass * planets[j].mass / (r * r);

            // Apply the force to the planets
            planets[i].vx += f * dx / r * dt;
            planets[i].vy += f * dy / r * dt;
            planets[j].vx -= f * dx / r * dt;
            planets[j].vy -= f * dy / r * dt;
        }

        // Update the positions of the planets
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Draw the planets
void draw() {
    for (int i = 0; i < 3; i++) {
        printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

int main() {
    // Initialize the simulation
    double dt = 0.001;
    int steps = 10000;

    // Run the simulation
    for (int i = 0; i < steps; i++) {
        update(dt);
    }

    // Draw the planets
    draw();

    return 0;
}