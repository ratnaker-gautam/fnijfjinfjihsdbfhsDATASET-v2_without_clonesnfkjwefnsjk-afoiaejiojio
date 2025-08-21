//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: ultraprecise
#include <stdio.h>
#include <math.h>

#define G 6.674e-11  // Gravitational constant in m^3 kg^-1 s^-2
#define DT 1.0       // Time step in seconds

// Structure to represent a planet
typedef struct {
    double mass;     // Mass in kilograms
    double radius;   // Radius in meters
    double x;        // X-coordinate in meters
    double y;        // Y-coordinate in meters
    double vx;       // X-velocity in meters per second
    double vy;       // Y-velocity in meters per second
} Planet;

// Function to calculate the force between two planets
void calculateForce(Planet *p1, Planet *p2) {
    // Calculate the distance between the planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double r = sqrt(dx * dx + dy * dy);

    // Calculate the force between the planets
    double f = G * p1->mass * p2->mass / (r * r);

    // Calculate the direction of the force
    double theta = atan2(dy, dx);

    // Apply the force to the planets
    p1->vx += f * cos(theta) / p1->mass * DT;
    p1->vy += f * sin(theta) / p1->mass * DT;
    p2->vx -= f * cos(theta) / p2->mass * DT;
    p2->vy -= f * sin(theta) / p2->mass * DT;
}

// Function to update the positions of the planets
void updatePositions(Planet *planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        // Update the position of the planet
        planets[i].x += planets[i].vx * DT;
        planets[i].y += planets[i].vy * DT;
    }
}

// Function to print the positions of the planets
void printPositions(Planet *planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        // Print the position of the planet
        printf("%f %f\n", planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    // Define the planets
    Planet planets[] = {
        {1.989e30, 6.371e6, 0.0, 0.0, 0.0, 0.0},  // Earth
        {5.684e24, 2.439e6, 0.0, 2.e8, 0.0, 30000.0},  // Moon
        {1.899e27, 6.991e7, 1.5e8, 0.0, 0.0, 20000.0},  // Mars
        {5.684e26, 6.052e6, 2.5e8, 0.0, 0.0, 15000.0},  // Venus
        {1.898e27, 7.149e7, 3.5e8, 0.0, 0.0, 10000.0}   // Jupiter
    };

    // Number of planets
    int numPlanets = sizeof(planets) / sizeof(planets[0]);

    // Run the simulation for 100 time steps
    for (int i = 0; i < 100; i++) {
        // Calculate the force between each pair of planets
        for (int j = 0; j < numPlanets; j++) {
            for (int k = j + 1; k < numPlanets; k++) {
                calculateForce(&planets[j], &planets[k]);
            }
        }

        // Update the positions of the planets
        updatePositions(planets, numPlanets);

        // Print the positions of the planets
        printPositions(planets, numPlanets);
    }

    return 0;
}