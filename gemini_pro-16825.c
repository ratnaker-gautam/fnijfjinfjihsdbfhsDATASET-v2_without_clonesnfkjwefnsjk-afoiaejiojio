//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define G 6.67408e-11           // Gravitational constant (N m^2 / kg^2)
#define DAY 86400.0              // Number of seconds in a day (s)
#define YEAR (DAY * 365.25)      // Number of seconds in a year (s)
#define AU (149.6e9)             // Astronomical unit (m)
#define MASS_SUN (1.989e30)       // Mass of the Sun (kg)
#define MASS_EARTH (5.972e24)     // Mass of the Earth (kg)
#define RADIUS_EARTH (6.371e6)    // Radius of the Earth (m)

typedef struct {
    double mass;       // Mass of the planet (kg)
    double radius;     // Radius of the planet (m)
    double x;         // X-coordinate of the planet (m)
    double y;         // Y-coordinate of the planet (m)
    double vx;        // X-velocity of the planet (m/s)
    double vy;        // Y-velocity of the planet (m/s)
} planet_t;

void init_planets(planet_t *planets, int n) {
    // Initialize the planets with their initial positions and velocities
    planets[0].mass = MASS_SUN;
    planets[0].radius = 0.0;
    planets[0].x = 0.0;
    planets[0].y = 0.0;
    planets[0].vx = 0.0;
    planets[0].vy = 0.0;

    planets[1].mass = MASS_EARTH;
    planets[1].radius = RADIUS_EARTH;
    planets[1].x = 1.5 * AU;
    planets[1].y = 0.0;
    planets[1].vx = 0.0;
    planets[1].vy = -29.78 * AU / YEAR;
}

void calculate_forces(planet_t *planets, int n) {
    // Calculate the gravitational forces between the planets
    for (int i = 0; i < n; i++) {
        for (int j = i + 1; j < n; j++) {
            // Calculate the distance between the planets
            double dx = planets[i].x - planets[j].x;
            double dy = planets[i].y - planets[j].y;
            double distance = sqrt(dx * dx + dy * dy);

            // Calculate the gravitational force between the planets
            double force = G * planets[i].mass * planets[j].mass / (distance * distance);

            // Calculate the direction of the gravitational force
            double fx = force * dx / distance;
            double fy = force * dy / distance;

            // Apply the gravitational force to the planets
            planets[i].vx += fx / planets[i].mass * DAY;
            planets[i].vy += fy / planets[i].mass * DAY;
            planets[j].vx -= fx / planets[j].mass * DAY;
            planets[j].vy -= fy / planets[j].mass * DAY;
        }
    }
}

void update_positions(planet_t *planets, int n) {
    // Update the positions of the planets
    for (int i = 0; i < n; i++) {
        planets[i].x += planets[i].vx * DAY;
        planets[i].y += planets[i].vy * DAY;
    }
}

void print_planets(planet_t *planets, int n) {
    // Print the positions of the planets
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (x, y) = (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

int main() {
    // Initialize the planets
    planet_t planets[2];
    init_planets(planets, 2);

    // Simulate the solar system for 10 years
    for (int i = 0; i < 10 * 365.25; i++) {
        // Calculate the gravitational forces between the planets
        calculate_forces(planets, 2);

        // Update the positions of the planets
        update_positions(planets, 2);
    }

    // Print the final positions of the planets
    print_planets(planets, 2);

    return 0;
}