//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define G 6.673e-11 // Gravitational constant
#define M_EARTH 5.972e24 // Earth's mass (kg)
#define R_EARTH 6.371e6 // Earth's radius (m)

#define NUM_PLANETS 1000 // Number of planets

// Structure to represent a planet
typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (m)
    double x; // X-coordinate (m)
    double y; // Y-coordinate (m)
    double vx; // X-velocity (m/s)
    double vy; // Y-velocity (m/s)
} Planet;

// Function to initialize a planet
Planet init_planet(double mass, double radius, double x, double y, double vx, double vy) {
    Planet planet;
    planet.mass = mass;
    planet.radius = radius;
    planet.x = x;
    planet.y = y;
    planet.vx = vx;
    planet.vy = vy;
    return planet;
}

// Function to calculate the gravitational force between two planets
double gravitational_force(Planet p1, Planet p2) {
    double dx = p2.x - p1.x;
    double dy = p2.y - p1.y;
    double dist = sqrt(dx*dx + dy*dy);
    double force = G * p1.mass * p2.mass / (dist*dist);
    return force;
}

// Function to calculate the acceleration of a planet due to gravity
void calc_acceleration(Planet *p, Planet *planets, int num_planets) {
    double fx = 0.0;
    double fy = 0.0;
    for (int i = 0; i < num_planets; i++) {
        if (p == &planets[i]) {
            continue;
        }
        double force = gravitational_force(*p, planets[i]);
        double dx = planets[i].x - p->x;
        double dy = planets[i].y - p->y;
        fx += force * dx / sqrt(dx*dx + dy*dy);
        fy += force * dy / sqrt(dx*dx + dy*dy);
    }
    p->vx += fx * p->mass / p->radius;
    p->vy += fy * p->mass / p->radius;
}

// Function to update the position and velocity of a planet
void update_planet(Planet *p, double dt) {
    p->x += p->vx * dt;
    p->y += p->vy * dt;
}

// Main function
int main(int argc, char **argv) {
    // Initialize random number generator
    srand(time(NULL));

    // Create array of planets
    Planet planets[NUM_PLANETS];

    // Initialize planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i] = init_planet(
            (rand() / (double)RAND_MAX) * 1e24, // Mass (kg)
            (rand() / (double)RAND_MAX) * 1e6, // Radius (m)
            (rand() / (double)RAND_MAX) * R_EARTH * 2, // X-coordinate (m)
            (rand() / (double)RAND_MAX) * R_EARTH * 2, // Y-coordinate (m)
            (rand() / (double)RAND_MAX) * 100, // X-velocity (m/s)
            (rand() / (double)RAND_MAX) * 100 // Y-velocity (m/s)
        );
    }

    // Simulation loop
    double dt = 1.0 / 60.0; // Time step (s)
    for (int i = 0; i < 10000; i++) {
        // Calculate acceleration of each planet
        for (int j = 0; j < NUM_PLANETS; j++) {
            calc_acceleration(&planets[j], planets, NUM_PLANETS);
        }

        // Update position and velocity of each planet
        for (int j = 0; j < NUM_PLANETS; j++) {
            update_planet(&planets[j], dt);
        }
    }

    // Print final positions of planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i, planets[i].x, planets[i].y);
    }

    return 0;
}