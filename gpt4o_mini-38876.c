//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 6.96e8     // Sun radius in meters
#define EARTH_RADIUS 6.37e6   // Earth radius in meters
#define AU 1.496e11           // Astronomical Unit in meters
#define TIME_STEP 0.1          // Time step in seconds

typedef struct {
    char name[20];
    double distanceFromSun; // in meters
    double radius;          // in meters
    double orbitSpeed;      // in meters/second
    double angle;           // current angle in the orbit
} Planet;

// Function to calculate the position of a planet in Cartesian coordinates
void calculatePosition(Planet *planet, double *x, double *y) {
    *x = planet->distanceFromSun * cos(planet->angle);
    *y = planet->distanceFromSun * sin(planet->angle);
}

// Function to print the status of the solar system
void printSolarSystem(Planet planets[], int numPlanets) {
    printf("\n--- A Romantic Journey Through The Solar System ---\n");
    for (int i = 0; i < numPlanets; i++) {
        double x, y;
        calculatePosition(&planets[i], &x, &y);
        printf("Planet: %s, Position: (%.2f, %.2f), Distance from Sun: %.2f km\n",
               planets[i].name, x/1000, y/1000, planets[i].distanceFromSun/1000);
    }
    printf("\n----------------------------------------------\n");
}

int main() {
    Planet planets[8] = {
        {"Mercury", 0.39 * AU, 2.44e6, 47.87e3, 0.0},
        {"Venus", 0.72 * AU, 6.05e6, 35.02e3, 0.0},
        {"Earth", 1.0 * AU, EARTH_RADIUS, 29.78e3, 0.0},
        {"Mars", 1.52 * AU, 3.39e6, 24.07e3, 0.0},
        {"Jupiter", 5.2 * AU, 69.91e6, 13.07e3, 0.0},
        {"Saturn", 9.58 * AU, 58.23e6, 9.69e3, 0.0},
        {"Uranus", 19.22 * AU, 25.36e6, 6.81e3, 0.0},
        {"Neptune", 30.05 * AU, 24.64e6, 5.43e3, 0.0}
    };

    const int numPlanets = sizeof(planets) / sizeof(planets[0]);

    // Romantic ambiance as the simulation progresses
    printf("Let us embark upon a cosmic dance through the galaxy...\n");
    while (1) {
        for (int i = 0; i < numPlanets; i++) {
            planets[i].angle += (planets[i].orbitSpeed * TIME_STEP) / planets[i].distanceFromSun;
        }
        printSolarSystem(planets, numPlanets);
        usleep(500000); // Sleep for 0.5 seconds to create a gentle rhythm
    }

    return 0;
}