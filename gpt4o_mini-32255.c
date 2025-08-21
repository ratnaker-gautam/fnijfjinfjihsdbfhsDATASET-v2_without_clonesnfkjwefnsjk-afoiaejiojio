//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <math.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 50

typedef struct {
    char name[20];
    float distanceFromSun; // in AU (Astronomical Units)
    float size;            // in km
    float orbitSpeed;      // in degrees per day
    float currentAngle;    // in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    const char *names[] = {"NeoMercury", "CyberVenus", "TechEarth", "DataMars", 
                           "CyberJupiter", "NeonSaturn", "HackerUranus", "GlitchNeptune"};
    
    for(int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distanceFromSun = (i + 1) * 0.5; // Distances in AU
        planets[i].size = (i + 1) * 1000;            // Sizes in km
        planets[i].orbitSpeed = (i + 1) * 2;         // Speed in degrees per day
        planets[i].currentAngle = 0.0;                // Initialize the angle
    }
}

void updatePlanetPositions(Planet planets[]) {
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].currentAngle += planets[i].orbitSpeed;
        if (planets[i].currentAngle >= 360.0) {
            planets[i].currentAngle -= 360.0; // wrap around at 360 degrees
        }
    }
}

void displayPlanets(Planet planets[]) {
    printf("\033[1;34m"); // Change text color to blue (for the sun)
    printf("     *     \n"); // Simple representation of the sun
    sleep(1);
    printf("\033[0m"); // Reset color
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("\033[1;32m"); // Change text color to green for planets
        printf("%s: Distance=%.1f AU, Size=%.1f km, Angle=%.1f degrees\n", 
               planets[i].name, planets[i].distanceFromSun, 
               planets[i].size, planets[i].currentAngle);
        printf("\033[0m"); // Reset color
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    printf("\033[1;35m"); // Change text color to purple for the interface
    printf("Welcome to the Cyberpunk Solar System Simulation!\n");
    printf("Planets are represented with neon colors and orbiting speeds.\n");
    printf("\033[0m"); // Reset color

    for(int step = 0; step < SIMULATION_STEPS; step++) {
        printf("\nStep %d:\n", step + 1);
        updatePlanetPositions(planets);
        displayPlanets(planets);
        sleep(1); // Slow down the simulation for better visualization
    }

    printf("\033[1;31m"); // Change text color to red for exit message
    printf("Simulation complete. Feel the pulse of the Cyber Universe!\n");
    printf("\033[0m"); // Reset color

    return 0;
}