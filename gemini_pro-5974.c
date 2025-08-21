//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.67408e-11   // Gravitational constant
#define PI 3.1415926535 // Pi

// Planet struct
typedef struct planet {
    double mass;       // Mass in kilograms
    double x;         // X-coordinate in meters
    double y;         // Y-coordinate in meters
    double vx;        // X-velocity in meters per second
    double vy;        // Y-velocity in meters per second
} planet;

// Initialize a planet
void init_planet(planet *p, double mass, double x, double y, double vx, double vy) {
    p->mass = mass;
    p->x = x;
    p->y = y;
    p->vx = vx;
    p->vy = vy;
}

// Calculate the gravitational force between two planets
void calc_grav_force(planet *p1, planet *p2) {
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);
    double f = G * p1->mass * p2->mass / (r * r);
    p1->vx += f * dx / r;
    p1->vy += f * dy / r;
    p2->vx -= f * dx / r;
    p2->vy -= f * dy / r;
}

// Update the position and velocity of a planet
void update_planet(planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main program
int main() {
    // Create the planets
    planet sun, earth, moon;
    init_planet(&sun, 1.989e30, 0, 0, 0, 0);
    init_planet(&earth, 5.972e24, 1.5e11, 0, 0, 30000);
    init_planet(&moon, 7.348e22, 3.844e8, 0, 0, 1000);

    // Simulate the gravity for 1000 seconds
    for (int i = 0; i < 100000; i++) {
        // Calculate the gravitational force between the planets
        calc_grav_force(&sun, &earth);
        calc_grav_force(&sun, &moon);
        calc_grav_force(&earth, &moon);

        // Update the position and velocity of the planets
        update_planet(&sun, 0.01);
        update_planet(&earth, 0.01);
        update_planet(&moon, 0.01);
    }

    // Print the final positions of the planets
    printf("Sun: (%.2f, %.2f)\n", sun.x, sun.y);
    printf("Earth: (%.2f, %.2f)\n", earth.x, earth.y);
    printf("Moon: (%.2f, %.2f)\n", moon.x, moon.y);

    return 0;
}