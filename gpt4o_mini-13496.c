//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h> // for sleep function

#define NUM_PLANETS 8
#define SYS_RADIUS 500 // Maximum drawing radius for solar system representation

// Structure to hold planet information
typedef struct {
    char name[20];
    double distanceFromSun; // in arbitrary units
    double angle; // for circular motion
    double speed; // angular speed
} Planet;

// Function to initialize the planets
void initializePlanets(Planet planets[]) {
    // Initialize planets with name, distance from sun, angle, and speed
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distanceFromSun = 57.91;
    planets[0].speed = 4.74;
    planets[0].angle = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distanceFromSun = 108.2;
    planets[1].speed = 3.50;
    planets[1].angle = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distanceFromSun = 149.6;
    planets[2].speed = 2.98;
    planets[2].angle = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distanceFromSun = 227.9;
    planets[3].speed = 2.41;
    planets[3].angle = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distanceFromSun = 778.6;
    planets[4].speed = 1.31;
    planets[4].angle = 0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distanceFromSun = 1433.5;
    planets[5].speed = 0.97;
    planets[5].angle = 0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distanceFromSun = 2872.5;
    planets[6].speed = 0.68;
    planets[6].angle = 0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distanceFromSun = 4495.1;
    planets[7].speed = 0.54;
    planets[7].angle = 0;
}

// Function to update the position of planets
void updatePlanets(Planet planets[]) {
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Update angle based on speed
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360; // Keep angle within 0-359 degrees
        }
    }
}

// Function to draw the solar system (simple console representation)
void drawSolarSystem(Planet planets[]) {
    printf("\n--- Solar System Simulation ---\n");

    for(int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].distanceFromSun * cos(planets[i].angle * M_PI / 180.0);
        double y = planets[i].distanceFromSun * sin(planets[i].angle * M_PI / 180.0);

        printf("Planet: %s | Coordinates: (%.2f, %.2f)\n", planets[i].name, x, y);
    }
    printf("\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while(1) {
        drawSolarSystem(planets);
        updatePlanets(planets);
        sleep(1); // Delay for next update (1 second)
    }
    
    return 0;
}