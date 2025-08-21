//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char name[16];
    float distance; // distance from the sun in arbitrary units
    float size;     // size of the planet
    float angle;    // current angle in the orbit
} Planet;

void initializePlanets(Planet planets[]);
void updatePositions(Planet planets[]);
void displaySolarSystem(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    srand(time(NULL)); // seed for random number generation

    initializePlanets(planets);

    while (1) {
        system("clear"); // clear the console
        updatePositions(planets);
        displaySolarSystem(planets);
        usleep(500000); // sleep for half a second
    }

    return 0;
}

void initializePlanets(Planet planets[]) {
    // Initializing the planets with their properties
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 0.39;
    planets[0].size = 0.055;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 0.72;
    planets[1].size = 0.815;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 1.00;
    planets[2].size = 1.000;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 1.52;
    planets[3].size = 0.107;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 5.20;
    planets[4].size = 317.8;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 9.58;
    planets[5].size = 95.2;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 19.18;
    planets[6].size = 14.5;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 30.07;
    planets[7].size = 17.1;

    // Initialize angles to zero
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle = 0;
    }
}

void updatePositions(Planet planets[]) {
    // Update the angle for each planet to simulate orbital movement
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (1.0 / (i + 1)); // each planet moves at different rates
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // keep the angle within 0-360
        }
    }
}

void displaySolarSystem(Planet planets[]) {
    // Display the solar system with planets positions
    printf("Solar System Simulation:\n");
    printf("-------------------------------\n");
    
    for (int i = 0; i < NUM_PLANETS; i++) {
        float x = planets[i].distance * 10 * (float)cos(planets[i].angle * (3.14159265 / 180)); // convert angle to radians
        float y = planets[i].distance * 10 * (float)sin(planets[i].angle * (3.14159265 / 180));
        
        printf("%s: Distance = %.2f, Size = %.3f, Position = (%.2f, %.2f)\n", 
               planets[i].name, planets[i].distance, planets[i].size, x, y);
    }
}