//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double distance;    // Distance from the sun in million km
    double size;        // Radius in km
    double orbitSpeed;  // km/h
    double angle;       // Current angle in its orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with names, distances, sizes, and speeds
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].size = 2439.7;
    planets[0].orbitSpeed = 47.87;
    planets[0].angle = 0.0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.2;
    planets[1].size = 6051.8;
    planets[1].orbitSpeed = 35.02;
    planets[1].angle = 0.0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].size = 6371.0;
    planets[2].orbitSpeed = 29.78;
    planets[2].angle = 0.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.9;
    planets[3].size = 3389.5;
    planets[3].orbitSpeed = 24.077;
    planets[3].angle = 0.0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].size = 69911.0;
    planets[4].orbitSpeed = 13.07;
    planets[4].angle = 0.0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1433.5;
    planets[5].size = 58232.0;
    planets[5].orbitSpeed = 9.69;
    planets[5].angle = 0.0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2872.5;
    planets[6].size = 25362.0;
    planets[6].orbitSpeed = 6.81;
    planets[6].angle = 0.0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.1;
    planets[7].size = 24622.0;
    planets[7].orbitSpeed = 5.43;
    planets[7].angle = 0.0;
}

void updateOrbits(Planet planets[], double timeElapsed) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update angle based on the time elapsed and orbit speed
        planets[i].angle += (planets[i].orbitSpeed * timeElapsed) / planets[i].distance;
        
        // Keep angle in the range [0, 2*PI]
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\nCurrent positions of the planets in the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        printf("%s:\n\tDistance from Sun: %.2f million km\n\tPosition: (%.2f, %.2f)\n", 
               planets[i].name, planets[i].distance, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    double timeElapsed = 1.0; // Time in hours
    int simulationTime = 24; // Simulate for 24 hours
    int steps = simulationTime; // Number of updates
    
    for (int i = 0; i < steps; i++) {
        updateOrbits(planets, timeElapsed);
        displaySolarSystem(planets);

        // Wait for a short duration to simulate time passage (1 second)
        sleep(1);
    }
    
    return 0;
}