//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define PI 3.14159265358979323846
#define NUM_PLANETS 8
#define SPACE_SIZE 50

typedef struct {
    char name[20];
    double distanceFromSun; // in million km
    double orbitRadius; // in units
    double angle; // Current angle in orbit
    double speed; // degree moved per update
} Planet;

void initializePlanets(Planet planets[]) {
    // Define planets with their respective distance from sun and speed
    snprintf(planets[0].name, 20, "Mercury");
    planets[0].distanceFromSun = 57.91;
    planets[0].orbitRadius = 1;
    planets[0].angle = 0.0;
    planets[0].speed = 4.74;

    snprintf(planets[1].name, 20, "Venus");
    planets[1].distanceFromSun = 108.21;
    planets[1].orbitRadius = 1.5;
    planets[1].angle = 0.0;
    planets[1].speed = 3.50;

    snprintf(planets[2].name, 20, "Earth");
    planets[2].distanceFromSun = 149.6;
    planets[2].orbitRadius = 2.0;
    planets[2].angle = 0.0;
    planets[2].speed = 2.98;

    snprintf(planets[3].name, 20, "Mars");
    planets[3].distanceFromSun = 227.92;
    planets[3].orbitRadius = 2.5;
    planets[3].angle = 0.0;
    planets[3].speed = 2.41;

    snprintf(planets[4].name, 20, "Jupiter");
    planets[4].distanceFromSun = 778.57;
    planets[4].orbitRadius = 10.0;
    planets[4].angle = 0.0;
    planets[4].speed = 1.31;

    snprintf(planets[5].name, 20, "Saturn");
    planets[5].distanceFromSun = 1433.5;
    planets[5].orbitRadius = 12.0;
    planets[5].angle = 0.0;
    planets[5].speed = 0.97;

    snprintf(planets[6].name, 20, "Uranus");
    planets[6].distanceFromSun = 2872.5;
    planets[6].orbitRadius = 15.0;
    planets[6].angle = 0.0;
    planets[6].speed = 0.68;

    snprintf(planets[7].name, 20, "Neptune");
    planets[7].distanceFromSun = 4495.1;
    planets[7].orbitRadius = 18.0;
    planets[7].angle = 0.0;
    planets[7].speed = 0.54;
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed; // Update angle
        if (planets[i].angle >= 360.0) {
            planets[i].angle -= 360.0; // Maintain angle between 0 and 360
        }
    }
}

void clearScreen() {
    printf("\033[H\033[J"); // ANSI escape code to clear the screen
}

void drawSolarSystem(Planet planets[]) {
    clearScreen();
    printf("Solar System Simulation\n");
    printf("-----------------------\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].orbitRadius * 10 * cos(planets[i].angle * PI / 180.0);
        double y = planets[i].orbitRadius * 10 * sin(planets[i].angle * PI / 180.0);
        
        // Positioning in an ASCII grid
        int px = x + SPACE_SIZE / 2; // Adjust for the center
        int py = y + SPACE_SIZE / 2; // Adjust for the center
        
        // Draw the planets on the grid
        for (int h = 0; h < SPACE_SIZE; h++) {
            for (int w = 0; w < SPACE_SIZE; w++) {
                if (h == py && w == px) {
                    printf("%s ", planets[i].name);
                } else {
                    printf(" . ");
                }
            }
            printf("\n");
        }
        printf("\n");
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        drawSolarSystem(planets);
        updatePlanets(planets);
        usleep(500000); // Sleep for 0.5 seconds
    }

    return 0;
}