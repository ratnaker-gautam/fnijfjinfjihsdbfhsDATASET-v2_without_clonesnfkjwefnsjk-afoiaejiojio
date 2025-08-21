//GPT-4o-mini DATASET v1.0 Category: Planet Gravity Simulation ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <stdbool.h>
#include <unistd.h>

#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 3600 // Time step in seconds (1 hour)
#define NUM_PLANETS 3  // Number of planets to simulate
#define SIMULATION_TIME 86400 // Total simulation time in seconds (1 day)

// Structure to represent a planet
typedef struct {
    char name[20];
    double mass; // in kg
    double position[2]; // x and y coordinates
    double velocity[2]; // velocity in x and y directions
} Planet;

// Function to calculate distance between two planets
double calculateDistance(Planet *p1, Planet *p2) {
    double dx = p2->position[0] - p1->position[0];
    double dy = p2->position[1] - p1->position[1];
    return sqrt(dx * dx + dy * dy);
}

// Function to calculate gravitational force between two planets
void calculateGravitationalForce(Planet *p1, Planet *p2, double *force) {
    double distance = calculateDistance(p1, p2);
    if (distance == 0) return; // Avoid division by zero

    double fMagnitude = G * (p1->mass * p2->mass) / (distance * distance);
    double angle = atan2(p2->position[1] - p1->position[1], p2->position[0] - p1->position[0]);

    force[0] = fMagnitude * cos(angle); // Force in x direction
    force[1] = fMagnitude * sin(angle); // Force in y direction
}

// Function to update the velocity and position of each planet
void updatePlanet(Planet *p, double *netForce) {
    double ax = netForce[0] / p->mass;  // Acceleration in x
    double ay = netForce[1] / p->mass;  // Acceleration in y

    p->velocity[0] += ax * TIME_STEP; // Update velocity in x
    p->velocity[1] += ay * TIME_STEP; // Update velocity in y

    p->position[0] += p->velocity[0] * TIME_STEP; // Update position in x
    p->position[1] += p->velocity[1] * TIME_STEP; // Update position in y
}

// Function to print planet information
void printPlanetInfo(Planet *p) {
    printf("Planet: %s\n", p->name);
    printf("Mass: %e kg\n", p->mass);
    printf("Position: (%.2f, %.2f)\n", p->position[0], p->position[1]);
    printf("Velocity: (%.2f, %.2f)\n", p->velocity[0], p->velocity[1]);
    printf("--------------------------------------------\n");
}

int main() {
    // Define planets
    Planet planets[NUM_PLANETS] = {
        {"Earth", 5.972e24, {0.0, 0.0}, {0.0, 0.0}},
        {"Mars", 6.417e23, {225e9, 0.0}, {0.0, 24000.0}},
        {"Venus", 4.867e24, {108e9, 0.0}, {0.0, 35000.0}}
    };

    // Simulation loop
    for (int t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        printf("Time: %d seconds\n", t);
        
        for (int i = 0; i < NUM_PLANETS; i++) {
            double netForce[2] = {0.0, 0.0};

            for (int j = 0; j < NUM_PLANETS; j++) {
                if (i != j) {
                    double force[2];
                    calculateGravitationalForce(&planets[i], &planets[j], force);
                    netForce[0] += force[0]; // Net force in x
                    netForce[1] += force[1]; // Net force in y
                }
            }

            updatePlanet(&planets[i], netForce);
            printPlanetInfo(&planets[i]);
        }

        sleep(1); // Pause for a second
    }

    return 0;
}