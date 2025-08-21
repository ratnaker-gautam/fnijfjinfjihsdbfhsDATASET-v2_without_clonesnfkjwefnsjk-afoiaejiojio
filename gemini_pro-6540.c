//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define G 6.674e-11 // Gravitational constant in SI units
#define M_SUN 1.989e30 // Mass of the Sun in kg
#define M_EARTH 5.972e24 // Mass of the Earth in kg
#define M_JUPITER 1.899e27 // Mass of Jupiter in kg
#define M_SATURN 5.688e26 // Mass of Saturn in kg
#define M_URANUS 8.683e25 // Mass of Uranus in kg
#define M_NEPTUNE 1.024e26 // Mass of Neptune in kg
#define DT 3600 // Time step in seconds

// Structure to represent a planet
typedef struct {
    double mass; // Mass of the planet in kg
    double x; // X-coordinate of the planet's position in m
    double y; // Y-coordinate of the planet's position in m
    double vx; // X-component of the planet's velocity in m/s
    double vy; // Y-component of the planet's velocity in m/s
} Planet;

// Initialize the positions and velocities of the planets
void initialize_planets(Planet *planets) {
    // Sun
    planets[0].mass = M_SUN;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    // Earth
    planets[1].mass = M_EARTH;
    planets[1].x = 1.5e11;
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 30000;

    // Jupiter
    planets[2].mass = M_JUPITER;
    planets[2].x = 7.78e11;
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 13000;

    // Saturn
    planets[3].mass = M_SATURN;
    planets[3].x = 1.43e12;
    planets[3].y = 0;
    planets[3].vx = 0;
    planets[3].vy = 9000;

    // Uranus
    planets[4].mass = M_URANUS;
    planets[4].x = 2.87e12;
    planets[4].y = 0;
    planets[4].vx = 0;
    planets[4].vy = 6800;

    // Neptune
    planets[5].mass = M_NEPTUNE;
    planets[5].x = 4.5e12;
    planets[5].y = 0;
    planets[5].vx = 0;
    planets[5].vy = 5400;
}

// Calculate the gravitational force between two planets
void calculate_force(Planet *p1, Planet *p2, double *fx, double *fy) {
    double r = sqrt((p2->x - p1->x) * (p2->x - p1->x) + (p2->y - p1->y) * (p2->y - p1->y));
    *fx = G * p1->mass * p2->mass * (p2->x - p1->x) / (r * r * r);
    *fy = G * p1->mass * p2->mass * (p2->y - p1->y) / (r * r * r);
}

// Update the positions and velocities of the planets
void update_planets(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        // Calculate the total force on the planet
        double fx = 0;
        double fy = 0;
        for (int j = 0; j < n; j++) {
            if (i == j) {
                continue;
            }
            calculate_force(&planets[i], &planets[j], &fx, &fy);
        }

        // Update the planet's position
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;

        // Update the planet's velocity
        planets[i].vx += fx / planets[i].mass * DT;
        planets[i].vy += fy / planets[i].mass * DT;
    }
}

// Print the positions of the planets
void print_planets(Planet *planets, int n) {
    for (int i = 0; i < n; i++) {
        printf("Planet %d: (%.2f, %.2f)\n", i + 1, planets[i].x, planets[i].y);
    }
}

int main() {
    // Initialize the planets
    Planet planets[6];
    initialize_planets(planets);

    // Simulate the solar system for 100 years
    for (int i = 0; i < 100 * 365 * 24; i++) {
        // Update the positions and velocities of the planets
        update_planets(planets, 6);

        // Print the positions of the planets
        if (i % 100 == 0) {
            print_planets(planets, 6);
        }
    }

    return 0;
}