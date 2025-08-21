//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define SIMULATION_DAYS 365
#define PI 3.141592653589793

typedef struct {
    char name[20];
    double distance; // Distance from the sun (in million km)
    double diameter; // Diameter (in km)
    double orbitSpeed; // Orbital speed (in km/day)
    double angle; // Current angle in orbit (in degrees)
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialization of planets in the solar system
    snprintf(planets[0].name, 20, "Mercury");
    planets[0].distance = 57.91; // million km
    planets[0].diameter = 4879; // km
    planets[0].orbitSpeed = 47.87; // km/day
    planets[0].angle = 0;

    snprintf(planets[1].name, 20, "Venus");
    planets[1].distance = 108.21;
    planets[1].diameter = 12104;
    planets[1].orbitSpeed = 35.02;
    planets[1].angle = 0;

    snprintf(planets[2].name, 20, "Earth");
    planets[2].distance = 149.60;
    planets[2].diameter = 12756;
    planets[2].orbitSpeed = 29.78;
    planets[2].angle = 0;

    snprintf(planets[3].name, 20, "Mars");
    planets[3].distance = 227.92;
    planets[3].diameter = 6779;
    planets[3].orbitSpeed = 24.07;
    planets[3].angle = 0;

    snprintf(planets[4].name, 20, "Jupiter");
    planets[4].distance = 778.57;
    planets[4].diameter = 139820;
    planets[4].orbitSpeed = 13.07;
    planets[4].angle = 0;

    snprintf(planets[5].name, 20, "Saturn");
    planets[5].distance = 1426.73;
    planets[5].diameter = 116460;
    planets[5].orbitSpeed = 9.69;
    planets[5].angle = 0;

    snprintf(planets[6].name, 20, "Uranus");
    planets[6].distance = 2870.99;
    planets[6].diameter = 50724;
    planets[6].orbitSpeed = 6.81;
    planets[6].angle = 0;

    snprintf(planets[7].name, 20, "Neptune");
    planets[7].distance = 4497.06;
    planets[7].diameter = 49244;
    planets[7].orbitSpeed = 5.43;
    planets[7].angle = 0;
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (planets[i].orbitSpeed / planets[i].distance) * (360.0 / 365); // Update based on speed and distance
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Reset angle if it crosses 360 degrees
        }
    }
}

void displayPlanetInfo(const Planet planets[], int day) {
    printf("Day %d:\n", day);
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("  %s: Angle = %.2f degrees, Distance from Sun = %.2f million km, Diameter = %.0f km\n", 
               planets[i].name, planets[i].angle, planets[i].distance, planets[i].diameter);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    for (int day = 1; day <= SIMULATION_DAYS; day++) {
        updatePlanetPositions(planets);
        displayPlanetInfo(planets, day);
        // Sleep for 1 second to simulate real-time (optional, uncomment for slower output)
        // sleep(1);
    }

    return 0;
}