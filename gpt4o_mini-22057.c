//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: multivariable
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SIMULATION_STEPS 100
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance; // in millions of kilometers
    double diameter; // in kilometers
    double speed;    // in kilometers per hour
    double angle;    // current angle in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Initializing planets with name, distance from sun, diameter, and speed
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.9;  // Distance from sun
    planets[0].diameter = 4878;   // Diameter in km
    planets[0].speed = 47.87;      // Speed in km/h
    planets[0].angle = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].diameter = 12104;
    planets[1].speed = 35.02;
    planets[1].angle = 0.0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].diameter = 12742;
    planets[2].speed = 29.78;
    planets[2].angle = 0.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].diameter = 6779;
    planets[3].speed = 24.07;
    planets[3].angle = 0.0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.5;
    planets[4].diameter = 139820;
    planets[4].speed = 13.07;
    planets[4].angle = 0.0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1427;
    planets[5].diameter = 116460;
    planets[5].speed = 9.69;
    planets[5].angle = 0.0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2871;
    planets[6].diameter = 50724;
    planets[6].speed = 6.81;
    planets[6].angle = 0.0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4497.1;
    planets[7].diameter = 49244;
    planets[7].speed = 5.43;
    planets[7].angle = 0.0;
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the angle based on speed
        planets[i].angle += (planets[i].speed / planets[i].distance) * (360.0 / 24); // Simplified daily movement
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Keep the angle within [0, 360)
        }
    }
}

void displaySolarSystem(Planet planets[], int step) {
    printf("\nSimulation Step: %d\n", step);
    printf("---------------------------------------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%s:\n", planets[i].name);
        printf("  Distance from Sun: %.1f million km\n", planets[i].distance);
        printf("  Diameter: %.1f km\n", planets[i].diameter);
        printf("  Angle: %.2f degrees\n", planets[i].angle);
        printf("---------------------------------------------------\n");
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    for (int step = 0; step < SIMULATION_STEPS; step++) {
        updatePlanetPositions(planets);
        displaySolarSystem(planets, step);
        usleep(500000); // Sleep for half a second for a smoother display
    }

    return 0;
}