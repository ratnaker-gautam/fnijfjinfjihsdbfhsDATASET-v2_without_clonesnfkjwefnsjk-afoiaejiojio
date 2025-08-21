//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 10

typedef struct {
    char name[20];
    double distance; // Distance from the sun
    double size;     // Size of the planet
    double orbitTime; // Time taken to complete one orbit
    double angle;    // Current angle in orbit
} Planet;

// Function to initialize planets
void initializePlanets(Planet planets[]) {
    // Define planets with distance from the sun, their size, and their orbit time in years
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 0.39;
    planets[0].size = 0.003; // relative size
    planets[0].orbitTime = 0.241;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 0.72;
    planets[1].size = 0.008;
    planets[1].orbitTime = 0.615;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 1.0;
    planets[2].size = 0.01;
    planets[2].orbitTime = 1.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 1.52;
    planets[3].size = 0.005;
    planets[3].orbitTime = 1.88;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 5.20;
    planets[4].size = 0.11;
    planets[4].orbitTime = 11.86;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 9.58;
    planets[5].size = 0.095;
    planets[5].orbitTime = 29.46;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 19.18;
    planets[6].size = 0.04;
    planets[6].orbitTime = 84.01;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 30.07;
    planets[7].size = 0.039;
    planets[7].orbitTime = 164.8;
}

// Function to simulate the orbits of the planets
void simulateSolarSystem(Planet planets[]) {
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        printf("\nStep %d:\n", step + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            // Update the planet's angle based on its orbit time
            planets[i].angle += (360.0 / (planets[i].orbitTime * 10)); // More steps to show gradual movement
            if (planets[i].angle >= 360.0) {
                planets[i].angle -= 360.0; // Keep angle within 0-360
            }

            // Display the planet's position
            printf("%s: Distance from Sun: %.2f AU, Angle: %.2f°\n", planets[i].name, planets[i].distance, planets[i].angle);
        }
        sleep(1); // Pause for a moment before the next step
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);
    printf("Welcome to the Peaceful Solar System Simulation!\n");
    printf("Observe the celestial bodies as they orbit around the Sun.\n\n");
    
    simulateSolarSystem(planets);
    
    printf("\nThank you for enjoying this peaceful journey through our Solar System!\n");
    return 0;
}