//GEMINI-pro DATASET v1.0 Category: Planet Gravity Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define GRAVITATIONAL_CONSTANT 6.674e-11
#define UPDATE_INTERVAL 0.01
#define SIMULATION_TIME 100.0

// Structure representing a planet
typedef struct {
    double mass;
    double x;
    double y;
    double vx;
    double vy;
} Planet;

// Function to calculate the gravitational force between two planets
void calculateGravitationalForce(Planet *p1, Planet *p2) {
    // Calculate the distance between the two planets
    double dx = p2->x - p1->x;
    double dy = p2->y - p1->y;
    double distance = sqrt(dx * dx + dy * dy);

    // Calculate the gravitational force
    double force = GRAVITATIONAL_CONSTANT * p1->mass * p2->mass / (distance * distance);

    // Calculate the direction of the force
    double angle = atan2(dy, dx);

    // Apply the force to the first planet
    p1->vx += force * cos(angle) / p1->mass * UPDATE_INTERVAL;
    p1->vy += force * sin(angle) / p1->mass * UPDATE_INTERVAL;

    // Apply the force to the second planet
    p2->vx -= force * cos(angle) / p2->mass * UPDATE_INTERVAL;
    p2->vy -= force * sin(angle) / p2->mass * UPDATE_INTERVAL;
}

// Function to update the positions and velocities of the planets
void updatePlanets(Planet *planets, int numPlanets) {
    // Calculate the gravitational forces between all pairs of planets
    for (int i = 0; i < numPlanets; i++) {
        for (int j = i + 1; j < numPlanets; j++) {
            calculateGravitationalForce(&planets[i], &planets[j]);
        }
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x += planets[i].vx * UPDATE_INTERVAL;
        planets[i].y += planets[i].vy * UPDATE_INTERVAL;
    }
}

int main() {
    // Create an array of planets
    Planet planets[] = {
        {1.0e24, 0.0, 0.0, 0.0, 0.0},
        {1.0e23, 1.0e11, 0.0, 0.0, -1.0e3},
        {1.0e22, 2.0e11, 0.0, 0.0, 1.0e3},
    };

    // Calculate the initial gravitational forces between all pairs of planets
    for (int i = 0; i < 3; i++) {
        for (int j = i + 1; j < 3; j++) {
            calculateGravitationalForce(&planets[i], &planets[j]);
        }
    }

    // Run the simulation for a specified amount of time
    double time = 0.0;
    while (time < SIMULATION_TIME) {
        // Update the positions and velocities of the planets
        updatePlanets(planets, 3);

        // Print the positions of the planets
        printf("%f %f %f\n", planets[0].x, planets[0].y, planets[0].vx, planets[0].vy);
        printf("%f %f %f\n", planets[1].x, planets[1].y, planets[1].vx, planets[1].vy);
        printf("%f %f %f\n", planets[2].x, planets[2].y, planets[2].vx, planets[2].vy);

        // Increment the time
        time += UPDATE_INTERVAL;
    }

    return 0;
}