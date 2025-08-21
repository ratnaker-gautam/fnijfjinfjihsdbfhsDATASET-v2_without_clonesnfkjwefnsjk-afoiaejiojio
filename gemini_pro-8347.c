//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double mass;
    double x;
    double y;
} Planet;

// Constant for gravitational constant
#define G 6.67408e-11

// Function to calculate the force between two planets
double force(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * p1->mass * p2->mass / (r * r);
    return f;
}

// Function to update the velocity of a planet
void update_velocity(Planet *p, double fx, double fy, double dt) {
    p->x += fx * dt / p->mass;
    p->y += fy * dt / p->mass;
}

// Function to update the position of a planet
void update_position(Planet *p, double dt) {
    p->x += p->x * dt;
    p->y += p->y * dt;
}

// Function to run the simulation
void simulate(Planet *planets, int n, double dt) {
    for (int i = 0; i < n; i++) {
        double fx = 0;
        double fy = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) continue;
            double f = force(&planets[i], &planets[j]);
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            fx += f * dx / sqrt(dx * dx + dy * dy);
            fy += f * dy / sqrt(dx * dx + dy * dy);
        }
        update_velocity(&planets[i], fx, fy, dt);
    }
    for (int i = 0; i < n; i++) {
        update_position(&planets[i], dt);
    }
}

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.0, 0.0, 0.0},
        {0.1, 1.0, 0.0},
        {0.01, 2.0, 0.0}
    };

    // Set the time step
    double dt = 0.01;

    // Run the simulation for 1000 time steps
    for (int i = 0; i < 1000; i++) {
        simulate(planets, 3, dt);
    }

    // Print the final positions of the planets
    for (int i = 0; i < 3; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y);
    }

    return 0;
}