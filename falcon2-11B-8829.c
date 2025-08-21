//Falcon2-11B DATASET v1.0 Category: Planet Gravity Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define constants
#define GRAVITY 6.6743e-11  // Gravitational constant
#define DISTANCE 1.5       // Distance between planets in meters
#define MASS 1.0           // Mass of each planet in kg

// Define structures for planets
typedef struct planet {
    float x, y;
} planet;

// Function to calculate gravitational force between two planets
float calculateForce(planet p1, planet p2) {
    float distance = sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
    float force = GRAVITY * MASS * MASS / distance;
    return force;
}

// Function to simulate gravitational forces between planets
void simulateGravity(planet* planets, int numPlanets) {
    // Calculate initial positions and velocities of planets
    for (int i = 0; i < numPlanets; i++) {
        planets[i].x = rand() % 1000;
        planets[i].y = rand() % 1000;
        planets[i].x += (rand() % 100) / 10.0;
        planets[i].y += (rand() % 100) / 10.0;
    }
    
    // Calculate initial velocities
    for (int i = 0; i < numPlanets; i++) {
        for (int j = 0; j < numPlanets; j++) {
            if (i!= j) {
                planets[i].x += calculateForce(planets[i], planets[j]);
                planets[i].y += calculateForce(planets[i], planets[j]);
            }
        }
    }
    
    // Print final positions and velocities of planets
    for (int i = 0; i < numPlanets; i++) {
        printf("Planet %d: (%f, %f)\n", i + 1, planets[i].x, planets[i].y);
        printf("Velocity: (%f, %f)\n", planets[i].x, planets[i].y);
    }
}

// Main function
int main() {
    int numPlanets = 10;
    planet planets[numPlanets];
    simulateGravity(planets, numPlanets);
    return 0;
}