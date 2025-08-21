//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_PLANETS 8
#define TWO_PI 6.283185307179586

typedef struct {
    char name[20];
    double distance; // average distance from sun in millions of kilometers
    double diameter; // diameter in kilometers
    double orbitSpeed; // speed in km/s
    double angle; // current angle in orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Name, distance from sun, diameter, orbit speed
    const char* names[] = {"Mercury", "Venus", "Earth", "Mars", 
                           "Jupiter", "Saturn", "Uranus", "Neptune"};
    double distances[] = {57.91, 108.21, 149.60, 227.92, 
                          778.57, 1426.73, 2871.00, 4497.06};
    double diameters[] = {4879, 12104, 12756, 6792, 
                          139822, 116464, 50724, 49244};
    double speeds[] = {47.87, 35.02, 29.78, 24.07, 
                       13.07, 9.69, 6.81, 5.43};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].distance = distances[i];
        planets[i].diameter = diameters[i];
        planets[i].orbitSpeed = speeds[i];
        planets[i].angle = ((double)rand() / RAND_MAX) * TWO_PI; // random initial angle
    }
}

void updateOrbit(Planet* planet, double time) {
    planet->angle += planet->orbitSpeed * time / planet->distance;
    if (planet->angle > TWO_PI) {
        planet->angle -= TWO_PI;
    }
}

void displayPlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet: %s\n", planets[i].name);
        printf("Distance from Sun: %.2f million km\n", planets[i].distance);
        printf("Diameter: %.2f km\n", planets[i].diameter);
        printf("Orbit Speed: %.2f km/s\n", planets[i].orbitSpeed);
        printf("Current Angle: %.2f radians\n\n", planets[i].angle);
    }
}

int main() {
    srand(time(0)); // Seed for random number generation
    Planet planets[NUM_PLANETS];

    // Initialize planets
    initializePlanets(planets);

    // Simulation variables
    double simulationTime = 0.0; // in seconds
    const double timeStep = 3600.0; // 1 hour in seconds
    const double totalTime = 86400.0 * 30; // 30 days

    // Start simulation
    printf("Simulating the Solar System for the next 30 days...\n\n");
    
    while (simulationTime < totalTime) {
        displayPlanets(planets);

        // Update each planet's orbit
        for (int i = 0; i < NUM_PLANETS; i++) {
            updateOrbit(&planets[i], timeStep);
        }

        // Increment simulation time
        simulationTime += timeStep;

        // Wait for a bit (for demonstration purposes; in a real simulation, this would be managed differently)
        printf("Simulation Time: %.2f hours\n", simulationTime / 3600);
        printf("\nPress Enter to continue...\n");
        getchar();
    }

    printf("Simulation complete!\n");
    return 0;
}