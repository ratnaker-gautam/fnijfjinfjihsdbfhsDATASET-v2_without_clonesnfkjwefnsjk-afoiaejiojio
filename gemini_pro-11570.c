//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: sophisticated
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

// Defines the gravitational constant
#define G 6.674e-11

// Defines the time step for the simulation
#define DT 0.01

// Defines the maximum number of planets in the simulation
#define MAX_PLANETS 100

// Defines the structure of a planet
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

// Creates a planet with the given mass, position, and velocity
Planet create_planet(double mass, double x, double y, double vx, double vy) {
    Planet planet;
    planet.mass = mass;
    planet.x = x;
    planet.y = y;
    planet.vx = vx;
    planet.vy = vy;
    return planet;
}

// Computes the force between two planets
void compute_force(Planet *p1, Planet *p2) {
    // Computes the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Computes the force between the two planets
    double f = (G * p1->mass * p2->mass) / (r * r);

    // Computes the direction of the force
    double theta = atan2(dy, dx);

    // Applies the force to the two planets
    p1->vx += f * cos(theta) / p1->mass * DT;
    p1->vy += f * sin(theta) / p1->mass * DT;
    p2->vx -= f * cos(theta) / p2->mass * DT;
    p2->vy -= f * sin(theta) / p2->mass * DT;
}

// Updates the positions and velocities of the planets
void update_planets(Planet *planets, int num_planets) {
    // Updates the positions of the planets
    for (int i = 0; i < num_planets; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }

    // Updates the velocities of the planets
    for (int i = 0; i < num_planets; i++) {
        for (int j = i + 1; j < num_planets; j++) {
            compute_force(&planets[i], &planets[j]);
        }
    }
}

// Prints the positions of the planets
void print_planets(Planet *planets, int num_planets) {
    for (int i = 0; i < num_planets; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y);
    }
    printf("\n");
}

// Main function
int main() {
    // Creates the planets
    Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Adds a planet to the simulation
    planets[num_planets++] = create_planet(1.0, 0.0, 0.0, 0.0, 0.0);
    planets[num_planets++] = create_planet(1.0, 1.0, 0.0, 0.0, 0.0);
    planets[num_planets++] = create_planet(1.0, 0.0, 1.0, 0.0, 0.0);

    // Updates the planets for a number of time steps
    for (int i = 0; i < 1000; i++) {
        update_planets(planets, num_planets);
    }

    // Prints the positions of the planets
    print_planets(planets, num_planets);

    return 0;
}