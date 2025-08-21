//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Ken Thompson
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_GRAVITY 10.0 // Simplified gravitational pull of the sun
#define TIME_STEP 0.1    // Simulation time step

typedef struct {
    char name[20];
    float distance;   // Distance from the sun in arbitrary units
    float angle;      // Current angle in radians
    float speed;      // Angular speed in radians per time unit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initializing planets with names, distances, and speeds
    for (int i = 0; i < NUM_PLANETS; i++) {
        sprintf(planets[i].name, "Planet %d", i + 1);
        planets[i].distance = (i + 1) * 10; // Arbitrary distance values
        planets[i].angle = 0.0;
        planets[i].speed = (i + 1) * 0.1; // Angular speed increases with distance
    }
}

void updatePlanets(Planet planets[]) {
    // Update the angle of each planet based on its angular speed
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * TIME_STEP;
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Reset angle if it goes beyond 2π
        }
    }
}

void printPositions(Planet planets[]) {
    // Print the current position of each planet in a circular manner
    printf("\nCurrent positions of the planets:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * cos(planets[i].angle);
        float y = planets[i].distance * sin(planets[i].angle);
        printf("%s: (x: %.2f, y: %.2f)\n", planets[i].name, x, y);
    }
}

void simulateSolarSystem() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int t = 0; t < 100; t++) { // Run the simulation for 100 time steps
        updatePlanets(planets);
        printPositions(planets);
        usleep(500000); // Sleep for half a second for better visualization
    }
}

int main() {
    printf("Simulating the Solar System...\n");
    simulateSolarSystem();
    return 0;
}