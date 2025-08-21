//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 2
#define SCALE 5

typedef struct {
    char name[20];
    double distance; // Distance from the Sun
    double size; // Radius of the planet
    double angle; // Current angle for simulation
} Planet;

void initializePlanets(Planet *planets) {
    // Initialize the planets with their respective properties
    // Name, Distance from Sun, Size
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39 * SCALE;
    planets[0].size = 0.38 * SUN_RADIUS;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72 * SCALE;
    planets[1].size = 0.95 * SUN_RADIUS;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.0 * SCALE;
    planets[2].size = SUN_RADIUS;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52 * SCALE;
    planets[3].size = 0.53 * SUN_RADIUS;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20 * SCALE;
    planets[4].size = 11.21 * SUN_RADIUS;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58 * SCALE;
    planets[5].size = 9.45 * SUN_RADIUS;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22 * SCALE;
    planets[6].size = 4.01 * SUN_RADIUS;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.07 * SCALE;
    planets[7].size = 3.88 * SUN_RADIUS;

    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle = 0; // Initialize angle
    }
}

void drawSun() {
    printf(" ");
    for (int i = 0; i < SUN_RADIUS; i++) {
        printf("O");
    }
    printf("\n");
}

void drawPlanet(Planet planet) {
    int x = (int)(planet.distance * cos(planet.angle));
    int y = (int)(planet.distance * sin(planet.angle));
    
    for (int i = 0; i < y + 3; i++) printf("\n"); // Move down for Y position
    for (int j = 0; j < x + 20; j++) printf(" "); // Move right for X position
    printf("%s (size: %.2f)\n", planet.name, planet.size);
}

void updatePlanets(Planet *planets) {
    for(int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (0.02 * (i + 1)); // Different speeds for each planet
        if(planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Reset angle for circular movement
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        system("clear"); // Clear the console for the new draw
        drawSun();
        for (int i = 0; i < NUM_PLANETS; i++) {
            drawPlanet(planets[i]);
        }
        updatePlanets(planets);
        usleep(100000); // Sleep for a while to slow down the simulation
    }

    return 0;
}