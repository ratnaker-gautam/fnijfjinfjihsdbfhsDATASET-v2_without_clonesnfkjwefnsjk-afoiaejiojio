//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 3
#define PLANET_COUNT 8
#define ORBIT_INCREMENT 0.1
#define SCALE 5

typedef struct {
    char name[20];
    double distance; // Distance from the Sun
    double speed;    // Speed of the planet
    double angle;    // Current angle in its orbit
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planet properties: Name, Distance from Sun, Speed
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 0.39 * SCALE; // AU to arbitrary scale
    planets[0].speed = 4.74; // km/s

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 0.72 * SCALE;
    planets[1].speed = 3.59;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 1.0 * SCALE;
    planets[2].speed = 2.98;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 1.52 * SCALE;
    planets[3].speed = 2.41;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 5.20 * SCALE;
    planets[4].speed = 1.31;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 9.58 * SCALE;
    planets[5].speed = 0.97;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 19.22 * SCALE;
    planets[6].speed = 0.68;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 30.05 * SCALE;
    planets[7].speed = 0.54;
}

void updatePlanetPositions(Planet planets[], double deltaTime) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        // Update the angle based on speed and time
        planets[i].angle += (planets[i].speed * deltaTime) / planets[i].distance;
        if (planets[i].angle >= 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Keep angle within 0 to 2π
        }
    }
}

void drawSolarSystem(Planet planets[]) {
    system("clear"); // Clear the console

    // Draw Sun
    printf("     *   \n");
    printf("  *   *   *\n");
    printf("     *   \n");
    printf("      ☼\n"); // Representing the Sun

    // Draw planets
    for (int i = 0; i < PLANET_COUNT; i++) {
        double x = planets[i].distance * cos(planets[i].angle);
        double y = planets[i].distance * sin(planets[i].angle);
        
        int posX = (int)(x + 40); // Centering the drawing
        int posY = (int)(12 - y);
        
        if (posX >= 0 && posX < 80 && posY >= 0 && posY < 24) {
            // Placing planets in a simulated 80x24 grid
            printf("\033[%d;%dH%s", posY, posX, planets[i].name);
        }
    }
    
    printf("\033[0;0H"); // Reset cursor position to top left
    fflush(stdout); // Force the output to update
}

int main() {
    Planet planets[PLANET_COUNT];

    initializePlanets(planets);

    double simulationTime = 0.0;
    double timeStep = 0.1;

    while (1) {
        updatePlanetPositions(planets, timeStep);
        drawSolarSystem(planets);
        simulationTime += timeStep;
        usleep(100000); // Sleep for 100 milliseconds
    }

    return 0;
}