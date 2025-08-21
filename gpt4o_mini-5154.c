//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_TIME 1000
#define TIME_STEP 100

typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double velocity; // Orbital velocity in km/s
    double angle;    // Current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planets with arbitrary values for distance and velocity
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 57.91; // million km
    planets[0].velocity = 47.87; // km/s
    planets[0].angle = 0;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 108.21; // million km
    planets[1].velocity = 35.02; // km/s
    planets[1].angle = 0;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 149.60; // million km
    planets[2].velocity = 29.78; // km/s
    planets[2].angle = 0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 227.92; // million km
    planets[3].velocity = 24.07; // km/s
    planets[3].angle = 0;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 778.57; // million km
    planets[4].velocity = 13.07; // km/s
    planets[4].angle = 0;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 1433.50; // million km
    planets[5].velocity = 9.69; // km/s
    planets[5].angle = 0;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 2872.46; // million km
    planets[6].velocity = 6.81; // km/s
    planets[6].angle = 0;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 4495.06; // million km
    planets[7].velocity = 5.43; // km/s
    planets[7].angle = 0;
}

void updatePlanetPosition(Planet *planet, double time) {
    planet->angle += (planet->velocity * time) / planet->distance;
    if (planet->angle >= 360) {
        planet->angle -= 360;
    }
}

void displaySolarSystem(Planet planets[]) {
    printf("\nSolar System Simulation\n");
    printf("=======================\n");
    printf("%-10s %-15s %-15s %-10s\n", "Planet", "Distance (M km)", "Velocity (km/s)", "Angle (deg)");
    printf("------------------------------------------------------\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s %-15.2f %-15.2f %-10.2f\n", 
               planets[i].name, 
               planets[i].distance,
               planets[i].velocity, 
               planets[i].angle);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int t = 0; t < SIMULATION_TIME; t += TIME_STEP) {
        displaySolarSystem(planets);

        for (int i = 0; i < NUM_PLANETS; i++) {
            updatePlanetPosition(&planets[i], TIME_STEP / 1000.0); // Convert TIME_STEP to seconds
        }

        usleep(500000); // Sleep for 0.5 seconds for better visual effect
    }

    return 0;
}