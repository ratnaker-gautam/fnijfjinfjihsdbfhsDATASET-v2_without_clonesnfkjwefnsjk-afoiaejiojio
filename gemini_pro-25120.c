//GEMINI-pro DATASET v1.0 Category: Physics simulation ; Style: lively
// Gravitational Force Simulation in Space
// Simulate the movement of planets around a star

#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1000.0 // Time step

// Planet structure
typedef struct {
    double mass; // Mass of the planet
    double x; // X coordinate
    double y; // Y coordinate
    double vx; // Velocity in X direction
    double vy; // Velocity in Y direction
} Planet;

// Star structure
typedef struct {
    double mass; // Mass of the star
    double x; // X coordinate
    double y; // Y coordinate
} Star;

// Initialize the system
void init_system(Planet *planets, int num_planets, Star *star) {
    // Initialize the star
    star->mass = 1e30; // Mass of the sun
    star->x = 0.0; // X coordinate of the sun
    star->y = 0.0; // Y coordinate of the sun

    // Initialize the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].mass = 1e24; // Mass of the planets
        planets[i].x = 5e10 * (i + 1); // X coordinate of the planet
        planets[i].y = 0.0; // Y coordinate of the planet
        planets[i].vx = 0.0; // Velocity in X direction
        planets[i].vy = 2e3; // Velocity in Y direction
    }
}

// Calculate the gravitational force between two objects
void calc_grav_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    // Calculate the distance between the two objects
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    *fx = f * dx / r;
    *fy = f * dy / r;
}

// Update the velocity and position of the planets
void update_system(Planet *planets, int num_planets, Star *star, double dt) {
    // Calculate the gravitational force on each planet
    for (int i = 0; i < num_planets; i++) {
        double fx = 0.0;
        double fy = 0.0;
        calc_grav_force(&planets[i], star, &fx, &fy);
        for (int j = 0; j < i; j++) {
            double fxi = 0.0;
            double fyj = 0.0;
            calc_grav_force(&planets[i], &planets[j], &fxi, &fyj);
            fx += fxi;
            fy += fyj;
        }
        for (int j = i + 1; j < num_planets; j++) {
            double fxj = 0.0;
            double fyj = 0.0;
            calc_grav_force(&planets[i], &planets[j], &fxj, &fyj);
            fx += fxj;
            fy += fyj;
        }

        // Update the velocity of the planet
        planets[i].vx += fx * dt / planets[i].mass;
        planets[i].vy += fy * dt / planets[i].mass;

        // Update the position of the planet
        planets[i].x += planets[i].vx * dt;
        planets[i].y += planets[i].vy * dt;
    }
}

// Main function
int main() {
    // Initialize the system
    int num_planets = 10;
    Planet planets[num_planets];
    Star star;
    init_system(planets, num_planets, &star);

    // Simulate the system
    for (int i = 0; i < 10000; i++) {
        // Update the system
        update_system(planets, num_planets, &star, DT);

        // Print the position of the planets
        int over_star = 0;
        for (int i = 0; i < num_planets; i++) {
            printf("Planet %d: (%.2lf, %.2lf)\n", i + 1, planets[i].x, planets[i].y);
            if ( sqrt(planets[i].x * planets[i].x + planets[i].y * planets[i].y ) <= 6.955e8 )
            {
                over_star = 1;
            }
        }

        if (over_star)
        {
            printf("Warning: At least one planet has fallen into the star.\n");
            break;
        }
    }

    return 0;
}