//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define ITERATIONS 100
#define TIME_STEP 0.01

typedef struct {
    char name[20];
    double mass; // in kg
    double distance; // in million km
    double orbitSpeed; // in km/s
    double angle; // current angle in degrees
} Planet;

void initializePlanets(Planet *planets) {
    // Initializing planets with names, masses, distances, and orbit speeds
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].mass = 3.285e23;
    planets[0].distance = 57.91; // million km
    planets[0].orbitSpeed = 47.87;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].mass = 4.867e24;
    planets[1].distance = 108.21; // million km
    planets[1].orbitSpeed = 35.02;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].mass = 5.972e24;
    planets[2].distance = 149.60; // million km
    planets[2].orbitSpeed = 29.78;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].mass = 6.417e23;
    planets[3].distance = 227.92; // million km
    planets[3].orbitSpeed = 24.07;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].mass = 1.898e27;
    planets[4].distance = 778.57; // million km
    planets[4].orbitSpeed = 13.07;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].mass = 5.683e26;
    planets[5].distance = 1433.5; // million km
    planets[5].orbitSpeed = 9.69;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].mass = 8.681e25;
    planets[6].distance = 2872.5; // million km
    planets[6].orbitSpeed = 6.81;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].mass = 1.024e26;
    planets[7].distance = 4495.1; // million km
    planets[7].orbitSpeed = 5.43;
}

void updatePlanets(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitSpeed * TIME_STEP; // Update angle
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle after a full orbit
        }
    }
}

void printSolarSystem(Planet *planets) {
    printf("\nThe Solar System Simulation:\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Mass: %.2e kg\n", planets[i].mass);
        printf("Distance from Sun: %.2f million km\n", planets[i].distance);
        printf("Current Angle: %.2f degrees\n", planets[i].angle);
        printf("Orbit Speed: %.2f km/s\n", planets[i].orbitSpeed);
        printf("-------------------------------------------------\n");
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);

    for (int i = 0; i < ITERATIONS; i++) {
        printSolarSystem(planets);
        updatePlanets(planets);
        usleep(500000); // introduce a slight pause for better visualization
    }
    
    printf("Simulation complete! Thank you for orbiting through our Solar System!\n");
    return 0;
}