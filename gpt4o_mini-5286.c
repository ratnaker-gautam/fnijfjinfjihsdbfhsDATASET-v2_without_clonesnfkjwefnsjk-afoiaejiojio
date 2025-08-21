//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // For sleep function

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    float distanceFromSun; // In million kilometers
    float orbitalPeriod;    // In Earth days 
    float rotationPeriod;    // In Earth hours 
    float currentAngle;     // Angle in the orbit
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize planets with relevant data
    sprintf(planets[0].name, "Mercury");
    planets[0].distanceFromSun = 57.9;
    planets[0].orbitalPeriod = 88;
    planets[0].rotationPeriod = 1407.6;
    planets[0].currentAngle = 0;

    sprintf(planets[1].name, "Venus");
    planets[1].distanceFromSun = 108.2;
    planets[1].orbitalPeriod = 225;
    planets[1].rotationPeriod = 5832.5;
    planets[1].currentAngle = 0;

    sprintf(planets[2].name, "Earth");
    planets[2].distanceFromSun = 149.6;
    planets[2].orbitalPeriod = 365;
    planets[2].rotationPeriod = 24;
    planets[2].currentAngle = 0;

    sprintf(planets[3].name, "Mars");
    planets[3].distanceFromSun = 227.9;
    planets[3].orbitalPeriod = 687;
    planets[3].rotationPeriod = 24.6;
    planets[3].currentAngle = 0;

    sprintf(planets[4].name, "Jupiter");
    planets[4].distanceFromSun = 778.5;
    planets[4].orbitalPeriod = 4331;
    planets[4].rotationPeriod = 9.9;
    planets[4].currentAngle = 0;

    sprintf(planets[5].name, "Saturn");
    planets[5].distanceFromSun = 1427;
    planets[5].orbitalPeriod = 10747;
    planets[5].rotationPeriod = 10.7;
    planets[5].currentAngle = 0;

    sprintf(planets[6].name, "Uranus");
    planets[6].distanceFromSun = 2871;
    planets[6].orbitalPeriod = 30687;
    planets[6].rotationPeriod = 17.2;
    planets[6].currentAngle = 0;

    sprintf(planets[7].name, "Neptune");
    planets[7].distanceFromSun = 4497.1;
    planets[7].orbitalPeriod = 60190;
    planets[7].rotationPeriod = 16.1;
    planets[7].currentAngle = 0;
}

void updatePlanetPositions(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the angle of orbit based on the orbital period
        planets[i].currentAngle += 360.0 / (planets[i].orbitalPeriod / 30); // 30 days for visibility
        if (planets[i].currentAngle >= 360.0) {
            planets[i].currentAngle -= 360.0;
        }
    }
}

void displaySolarSystem(Planet *planets) {
    printf("\nThe Solar System Simulation:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s | Distance from Sun: %.1f million km | "
               "Current Angle in Orbit: %.1f degrees\n",
               planets[i].name, 
               planets[i].distanceFromSun, 
               planets[i].currentAngle);
    }
    printf("\n-------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    printf("Welcome to the Solar System Simulator!\n");
    printf("Watch the planets as they orbit around the Sun.\n");
    
    while (1) {
        displaySolarSystem(planets);
        updatePlanetPositions(planets);
        sleep(2); // Pause for 2 seconds before updating
    }

    return 0;
}