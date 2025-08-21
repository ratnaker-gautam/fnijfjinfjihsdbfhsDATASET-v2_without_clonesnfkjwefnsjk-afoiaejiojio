//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: random
#include <stdio.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 2
#define ORBIT_RADIUS_BASE 5
#define ORBIT_STEP 0.07

typedef struct {
    char name[10];
    double orbitRadius;
    double angle;
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize the planets with their names and orbit radii
    const char* names[NUM_PLANETS] = {"Mercury", "Venus", "Earth", "Mars", 
                                       "Jupiter", "Saturn", "Uranus", "Neptune"};
    double radii[NUM_PLANETS] = {ORBIT_RADIUS_BASE * 1, 
                                  ORBIT_RADIUS_BASE * 1.5,
                                  ORBIT_RADIUS_BASE * 2,
                                  ORBIT_RADIUS_BASE * 2.5,
                                  ORBIT_RADIUS_BASE * 3.5,
                                  ORBIT_RADIUS_BASE * 4.5,
                                  ORBIT_RADIUS_BASE * 5.5,
                                  ORBIT_RADIUS_BASE * 6.5};

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].orbitRadius = radii[i];
        planets[i].angle = 0;
    }
}

void drawSolarSystem(const Planet planets[]) {
    // Create a blank field
    for (int y = 20; y >= -20; y--) {
        for (int x = -40; x <= 40; x++) {
            int isPlanet = 0;

            // Draw the sun
            if (x * x + y * y < SUN_RADIUS * SUN_RADIUS) {
                printf("O");  // Drawing the sun
                continue;
            }

            // Draw each planet
            for (int i = 0; i < NUM_PLANETS; i++) {
                double planetX = planets[i].orbitRadius * cos(planets[i].angle);
                double planetY = planets[i].orbitRadius * sin(planets[i].angle);
                if ((int)planetX == x && (int)planetY == y) {
                    printf("%c", 'A' + i); // Drawing planet
                    isPlanet = 1;
                    break;
                }
            }

            if (!isPlanet) {
                printf(" ");
            }
        }
        printf("\n");
    }
    printf("\n\n");
}

void updatePlanets(Planet planets[]) {
    // Update the angle for each planet, simulating its orbit
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (1.0 / (i + 1)) * ORBIT_STEP; // Different speed for each planet
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        // Clear the screen
        printf("\033[H\033[J");

        // Draw the solar system
        drawSolarSystem(planets);

        // Update planets' positions
        updatePlanets(planets);

        // Sleep for a while before redrawing (simulate time passing)
        usleep(500000);  // 500 milliseconds
    }

    return 0;
}