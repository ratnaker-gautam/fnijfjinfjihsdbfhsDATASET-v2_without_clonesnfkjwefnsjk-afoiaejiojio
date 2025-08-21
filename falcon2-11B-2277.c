//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: introspective
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#define GRAVITY_CONSTANT 6.67430e-11
#define MAX_PLANETS 10

// Structure to hold planet information
typedef struct {
    float mass;
    float position[3];
    float velocity[3];
} Planet;

// Function to calculate gravitational force between two planets
float calculateGravity(Planet* p1, Planet* p2) {
    float distance = sqrt(pow(p1->position[0] - p2->position[0], 2) +
            pow(p1->position[1] - p2->position[1], 2) +
            pow(p1->position[2] - p2->position[2], 2));
    float force = GRAVITY_CONSTANT * p1->mass * p2->mass / distance / distance;
    return force;
}

// Function to update the position and velocity of all planets
void updatePlanets(Planet* planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        Planet* planet = &planets[i];
        float force[3] = {0};
        for (int j = 0; j < numPlanets; j++) {
            if (i!= j) {
                Planet* otherPlanet = &planets[j];
                float gravity = calculateGravity(planet, otherPlanet);
                force[0] += gravity * otherPlanet->position[0];
                force[1] += gravity * otherPlanet->position[1];
                force[2] += gravity * otherPlanet->position[2];
            }
        }
        planet->velocity[0] += force[0] / planet->mass;
        planet->velocity[1] += force[1] / planet->mass;
        planet->velocity[2] += force[2] / planet->mass;
        planet->position[0] += planet->velocity[0];
        planet->position[1] += planet->velocity[1];
        planet->position[2] += planet->velocity[2];
    }
}

// Function to print the position and velocity of all planets
void printPlanets(Planet* planets, int numPlanets) {
    for (int i = 0; i < numPlanets; i++) {
        Planet* planet = &planets[i];
        printf("Planet %d:\n", i+1);
        printf("Mass: %f\n", planet->mass);
        printf("Position: (%f, %f, %f)\n", planet->position[0], planet->position[1], planet->position[2]);
        printf("Velocity: (%f, %f, %f)\n", planet->velocity[0], planet->velocity[1], planet->velocity[2]);
        printf("\n");
    }
}

int main() {
    // Create an array of planets
    Planet planets[MAX_PLANETS];
    int numPlanets = sizeof(planets) / sizeof(planets[0]);

    // Set up initial conditions
    for (int i = 0; i < numPlanets; i++) {
        planets[i].mass = i + 1;
        planets[i].position[0] = i * 10.0 + 1.0;
        planets[i].position[1] = i * 10.0 + 2.0;
        planets[i].position[2] = i * 10.0 + 3.0;
        planets[i].velocity[0] = 0.0;
        planets[i].velocity[1] = 0.0;
        planets[i].velocity[2] = 0.0;
    }

    // Update the positions and velocities of the planets
    for (int i = 0; i < 100000; i++) {
        updatePlanets(planets, numPlanets);
    }

    // Print the final positions and velocities of the planets
    printf("Final positions and velocities:\n");
    printPlanets(planets, numPlanets);

    return 0;
}