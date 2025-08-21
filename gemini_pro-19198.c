//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant
#define DT 1.0       // Time step

// Structure to represent a planet
typedef struct {
    double mass;     // Mass of the planet (kg)
    double radius;   // Radius of the planet (m)
    double x;        // X-coordinate of the planet (m)
    double y;        // Y-coordinate of the planet (m)
    double vx;       // X-velocity of the planet (m/s)
    double vy;       // Y-velocity of the planet (m/s)
} Planet;

// Function to calculate the gravitational force between two planets
void calc_gravity(Planet *p1, Planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    double f = G * p1->mass * p2->mass / (r * r);
    double theta = atan2(dy, dx);

    p1->vx += f * cos(theta) / p1->mass * DT;
    p1->vy += f * sin(theta) / p1->mass * DT;
}

// Function to update the position and velocity of a planet
void update_planet(Planet *p) {
    p->x += p->vx * DT;
    p->y += p->vy * DT;
}

// Function to simulate the solar system
void simulate(Planet *planets, int num_planets, int time_steps) {
    for (int t = 0; t < time_steps; t++) {
        // Calculate the gravitational force between all pairs of planets
        for (int i = 0; i < num_planets; i++) {
            for (int j = i + 1; j < num_planets; j++) {
                calc_gravity(&planets[i], &planets[j]);
            }
        }

        // Update the position and velocity of each planet
        for (int i = 0; i < num_planets; i++) {
            update_planet(&planets[i]);
        }
    }
}

int main() {
    // Define the planets
    Planet planets[] = {
        {1.989e30, 6.963e8, 0.0, 0.0, 0.0, 0.0},  // Sun
        {5.972e24, 6.371e6, 1.496e11, 0.0, 0.0, 30000.0},  // Earth
        {7.348e22, 6.052e6, 2.279e11, 0.0, 0.0, 24000.0},  // Venus
        {1.899e27, 6.991e7, 7.785e11, 0.0, 0.0, 13000.0},  // Mars
        {5.685e26, 6.027e7, 1.382e12, 0.0, 0.0, 9000.0},   // Jupiter
        {8.683e25, 5.823e7, 2.793e12, 0.0, 0.0, 6000.0},   // Saturn
        {1.024e26, 5.112e7, 4.495e12, 0.0, 0.0, 5000.0},   // Uranus
        {1.274e26, 4.924e7, 5.913e12, 0.0, 0.0, 4000.0}   // Neptune
    };

    int num_planets = sizeof(planets) / sizeof(Planet);
    int time_steps = 10000;

    // Simulate the solar system
    simulate(planets, num_planets, time_steps);

    // Print the final positions of the planets
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y);
    }

    return 0;
}