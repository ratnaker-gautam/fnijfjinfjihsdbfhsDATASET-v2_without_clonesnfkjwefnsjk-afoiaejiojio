//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Constants
#define G 6.674e-11 // Gravitational constant
#define DT 1000 // Time step (seconds)
#define MASS_SUN 1.989e30 // Mass of the Sun (kg)
#define MASS_EARTH 5.972e24 // Mass of the Earth (kg)
#define MASS_MARS 6.417e23 // Mass of Mars (kg)
#define AU 1.496e11 // Astronomical unit (meters)

// Planet structures
typedef struct {
    double mass; // Mass (kg)
    double radius; // Radius (meters)
    double x; // X-coordinate (meters)
    double y; // Y-coordinate (meters)
    double vx; // X-velocity (meters per second)
    double vy; // Y-velocity (meters per second)
} Planet;

// Function prototypes
void initPlanets(Planet *planets);
void updatePositions(Planet *planets, int numPlanets);
void printPositions(Planet *planets, int numPlanets);

// Main program
int main() {
    // Initialize planets
    Planet planets[3];
    initPlanets(planets);

    // Update positions for 1 year (365.25 days * 86400 seconds per day)
    for (int i = 0; i < 365.25 * 86400; i += DT) {
        updatePositions(planets, 3);
    }

    // Print final positions
    printPositions(planets, 3);

    return 0;
}

// Initialize planets
void initPlanets(Planet *planets) {
    // Sun
    planets[0].mass = MASS_SUN;
    planets[0].radius = 6.957e8;
    planets[0].x = 0;
    planets[0].y = 0;
    planets[0].vx = 0;
    planets[0].vy = 0;

    // Earth
    planets[1].mass = MASS_EARTH;
    planets[1].radius = 6.371e6;
    planets[1].x = 1.5e11;
    planets[1].y = 0;
    planets[1].vx = 0;
    planets[1].vy = 30000;

    // Mars
    planets[2].mass = MASS_MARS;
    planets[2].radius = 3.396e6;
    planets[2].x = 2.492e11;
    planets[2].y = 0;
    planets[2].vx = 0;
    planets[2].vy = 24000;
}

// Update positions
void updatePositions(Planet *planets, int numPlanets) {
    // Calculate forces
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            double dx = planets[j].x - planets[i].x;
            double dy = planets[j].y - planets[i].y;
            double r = sqrt(dx * dx + dy * dy);
            double f = G * planets[i].mass * planets[j].mass / (r * r);
            planets[i].vx -= f * dx / r * DT / planets[i].mass;
            planets[i].vy -= f * dy / r * DT / planets[i].mass;
            planets[j].vx += f * dx / r * DT / planets[j].mass;
            planets[j].vy += f * dy / r * DT / planets[j].mass;
        }
    }

    // Update positions
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

// Print positions
void printPositions(Planet *planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%.2e, %.2e)\n", i + 1, planets[i].x / AU, planets[i].y / AU);
    }
}