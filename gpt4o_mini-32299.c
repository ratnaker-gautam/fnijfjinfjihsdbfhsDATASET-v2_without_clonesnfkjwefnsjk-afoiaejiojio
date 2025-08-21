//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double radius; // in kilometers
    double distance; // distance from the sun in kilometers
    double orbitSpeed; // in degrees per day
    double currentAngle; // in degrees
} Planet;

void initializePlanets(Planet planets[], int size) {
    // Initialize the planets with their respective properties
    Planet mercury = {"Mercury", 2439.7, 57909176, 4.74, 0.0};
    Planet venus = {"Venus", 6051.8, 108208000, 1.92, 0.0};
    Planet earth = {"Earth", 6371.0, 149597870, 1.0, 0.0};
    Planet mars = {"Mars", 3389.5, 227943824, 0.53, 0.0};
    Planet jupiter = {"Jupiter", 69911, 778340821, 0.084, 0.0};
    Planet saturn = {"Saturn", 58232, 1426666422, 0.034, 0.0};
    Planet uranus = {"Uranus", 25362, 2870658186, 0.014, 0.0};
    Planet neptune = {"Neptune", 24622, 4498396441, 0.006, 0.0};

    Planet solarSystem[] = {mercury, venus, earth, mars, jupiter, saturn, uranus, neptune};

    for (int i = 0; i < size; i++) {
        planets[i] = solarSystem[i];
    }
}

void updatePlanetPositions(Planet planets[], int size) {
    // Update the current angle of each planet
    for (int i = 0; i < size; i++) {
        planets[i].currentAngle += planets[i].orbitSpeed;
        if (planets[i].currentAngle >= 360.0) {
            planets[i].currentAngle -= 360.0;
        }
    }
}

void displaySolarSystem(Planet planets[], int size) {
    // Display the current state of the solar system
    printf("\nCurrent Positions of the Solar System:\n");
    printf("------------------------------------------------\n");
    printf("Sun (Center)\n");
    for (int i = 0; i < size; i++) {
        double radianAngle = planets[i].currentAngle * (PI / 180.0);
        double x = planets[i].distance * cos(radianAngle);
        double y = planets[i].distance * sin(radianAngle);
        printf("%s:\n", planets[i].name);
        printf("  Distance from Sun: %.2f km\n", planets[i].distance);
        printf("  Position (x, y): (%.2f, %.2f)\n", x, y);
        printf("------------------------------------------------\n");
    }
}

int main() {
    const int planetCount = 8; // Number of planets in our simulated solar system
    Planet planets[planetCount];

    // Initialize planets
    initializePlanets(planets, planetCount);
    
    // Run the simulation for a few orbits
    for (int day = 0; day < 30; day++) {
        printf("Day %d:\n", day + 1);
        displaySolarSystem(planets, planetCount);
        sleep(1); // Simulate a day passing in between updates
        updatePlanetPositions(planets, planetCount);
    }

    return 0;
}