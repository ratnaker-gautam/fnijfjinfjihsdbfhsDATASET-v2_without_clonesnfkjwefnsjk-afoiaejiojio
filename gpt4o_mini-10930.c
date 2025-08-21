//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265358979323846

typedef struct {
    char name[20];
    double distance; // Distance from the sun in million km
    double orbitTime; // Time for a full orbit in Earth days
    double currentAngle; // Angle in radians
} Planet;

void initializeSolarSystem(Planet planets[]) {
    // Initialize planets with name, distance, orbit time
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91;
    planets[0].orbitTime = 88.0;
    planets[0].currentAngle = 0.0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].orbitTime = 225.0;
    planets[1].currentAngle = 0.0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].orbitTime = 365.25;
    planets[2].currentAngle = 0.0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].orbitTime = 687.0;
    planets[3].currentAngle = 0.0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.6;
    planets[4].orbitTime = 4333.0;
    planets[4].currentAngle = 0.0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1433.5;
    planets[5].orbitTime = 10759.0;
    planets[5].currentAngle = 0.0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2872.5;
    planets[6].orbitTime = 30687.0;
    planets[6].currentAngle = 0.0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4495.1;
    planets[7].orbitTime = 60190.0;
    planets[7].currentAngle = 0.0;
}

void updatePlanetPositions(Planet planets[], double deltaTime) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Update the angle based on the orbit time and elapsed time
        planets[i].currentAngle += (2 * PI / planets[i].orbitTime) * deltaTime;
        if (planets[i].currentAngle >= 2 * PI) {
            planets[i].currentAngle -= 2 * PI; // Keep the angle within 0 to 2*PI
        }
    }
}

void displaySolarSystem(Planet planets[], double timeElapsed) {
    printf("Time Elapsed: %.2f days\n", timeElapsed);
    printf("The Romantic Dance of the Solar System:\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distance * cos(planets[i].currentAngle);
        double y = planets[i].distance * sin(planets[i].currentAngle);
        printf("%s: Position (%.2f, %.2f) in million km.\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializeSolarSystem(planets);

    double timeElapsed = 0.0;
    while (timeElapsed < 3000) { // Simulate for 3000 Earth days
        updatePlanetPositions(planets, 1.0); // Update positions every day
        displaySolarSystem(planets, timeElapsed);
        timeElapsed += 1.0; // Increase time by 1 day
        usleep(500000); // Pause for half a second for better visualization
    }

    printf("The celestial ballet continues, ever so romantically intertwined...\n");
    return 0;
}