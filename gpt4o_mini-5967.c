//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

// Constants
#define NUM_PLANETS 8
#define G 6.67430e-11 // Gravitational constant
#define TIME_STEP 1 // Time step in seconds

// Structure to represent a planet
typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // distance from the sun in meters
    double velocity; // velocity in m/s
    double position; // current position in meters
} Planet;

// Function to update the planet's position
void updatePosition(Planet *planet) {
    planet->position += planet->velocity * TIME_STEP;

    // Print the current position of the planet
    printf("%s is now at position: %.2f meters\n", planet->name, planet->position);
}

// Function to calculate gravitational attraction (dummy for this model)
double calculateGravitationalAttraction(Planet *planet) {
    return G * (1.989e30 * planet->mass) / (planet->distance * planet->distance); // Sun's mass = 1.989e30 kg
}

// Function to update velocity based on gravitational force
void updateVelocity(Planet *planet) {
    double force = calculateGravitationalAttraction(planet);
    double acceleration = force / planet->mass;
    planet->velocity += acceleration * TIME_STEP; // Update velocity based on acceleration
}

// Main simulation function
void simulateSolarSystem(Planet planets[]) {
    for (int time = 0; time < 10; time++) { // Simulate for 10 seconds
        printf("\n** Time: %d seconds **\n", time);
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateVelocity(&planets[i]);
            updatePosition(&planets[i]);
        }
        sleep(1); // Sleep for a while to observe the output
    }
}

int main() {
    // Initializing planets in the solar system
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 3.285e23, 57909176, 47.87, 0},
        {"Venus", 4.867e24, 108208000, 35.02, 0},
        {"Earth", 5.972e24, 149600000, 29.78, 0},
        {"Mars", 6.417e23, 227939100, 24.07, 0},
        {"Jupiter", 1.898e27, 778500000, 13.07, 0},
        {"Saturn", 5.683e26, 1433500000, 9.69, 0},
        {"Uranus", 8.681e25, 2872500000, 6.81, 0},
        {"Neptune", 1.024e26, 4495100000, 5.43, 0}
    };

    printf("Welcome to the Solar System Simulation!\n");
    simulateSolarSystem(planets);

    return 0;
}