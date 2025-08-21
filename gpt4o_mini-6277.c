//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

// Planet structure
typedef struct {
    const char *name; 
    double distanceFromSun; // in AU (Astronomical Units)
    double orbitalSpeed;    // in degrees per day
    double currentAngle;     // in degrees
} Planet;

// Function to initialize the planets
void initPlanets(Planet planets[]) {
    planets[0] = (Planet){"Mercury", 0.39, 4.74, 0.0};
    planets[1] = (Planet){"Venus", 0.72, 1.97, 0.0};
    planets[2] = (Planet){"Earth", 1.0, 1.0, 0.0};
    planets[3] = (Planet){"Mars", 1.52, 0.53, 0.0};
    planets[4] = (Planet){"Jupiter", 5.2, 0.08, 0.0};
    planets[5] = (Planet){"Saturn", 9.58, 0.03, 0.0};
    planets[6] = (Planet){"Uranus", 19.22, 0.01, 0.0};
    planets[7] = (Planet){"Neptune", 30.05, 0.01, 0.0};
}

// Function to update the planets' positions
void updatePositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].currentAngle += planets[i].orbitalSpeed;  // Increment the angle
        if (planets[i].currentAngle >= 360.0) {
            planets[i].currentAngle -= 360.0; // Reset if over 360 degrees
        }
    }
}

// Function to print the solar system status
void printSolarSystem(const Planet planets[]) {
    printf("\nCurrent positions of the planets in the Solar System:\n");
    printf("--------------------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s: Distance from Sun = %.2f AU, Current Angle = %.2f degrees\n", 
               planets[i].name, planets[i].distanceFromSun, planets[i].currentAngle);
    }
    printf("--------------------------------------------------------------\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initPlanets(planets);
    
    printf("Welcome to the Solar System Simulation!\n");
    printf("Press Ctrl+C to stop the simulation at any time.\n");

    while (1) {
        printSolarSystem(planets);
        updatePositions(planets);
        usleep(1000000);  // Sleep for 1 second
    }

    return 0;
}