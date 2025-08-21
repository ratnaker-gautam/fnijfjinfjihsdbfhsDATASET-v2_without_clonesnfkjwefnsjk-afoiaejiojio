//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: Linus Torvalds
#include <stdio.h>
#include <unistd.h> // For sleep()
#include <math.h> // For cos() and sin()

#define NUM_PLANETS 8
#define ORBIT_RADIUS_BASE 2
#define SIM_STEPS 100
#define SUN "*"

typedef struct {
    char name[20];
    int orbitRadius; // radius of the orbit from the sun
    double angle; // current angle in orbit
    double speed; // speed of the planet in degrees
} Planet;

void initializePlanets(Planet planets[]) {
    // Defining the planets and their orbit attributes
    const char *planetNames[] = {"Mercury", "Venus", "Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune"};
    const int orbitRadii[] = {1, 2, 3, 4, 6, 8, 10, 12};
    const double speeds[] = {4.74, 3.5, 2.98, 2.41, 1.31, 0.97, 0.68, 0.54}; // speed in degrees per iteration

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", planetNames[i]);
        planets[i].orbitRadius = ORBIT_RADIUS_BASE * orbitRadii[i];
        planets[i].angle = 0.0; 
        planets[i].speed = speeds[i];
    }
}

void displaySolarSystem(Planet planets[]) {
    for (int y = 10; y >= -10; y--) {
        for (int x = -20; x <= 20; x++) {
            int found = 0;

            // Check for planets
            for (int i = 0; i < NUM_PLANETS; i++) {
                int px = (int)(planets[i].orbitRadius * cos(planets[i].angle * M_PI / 180));
                int py = (int)(planets[i].orbitRadius * sin(planets[i].angle * M_PI / 180));
                
                if (x == px && y == py) {
                    printf("%s", planets[i].name[0]);
                    found = 1;
                    break;
                }
            }

            // Check for the Sun
            if (x == 0 && y == 0) {
                printf("%s", SUN);
                found = 1;
            }

            if (!found)
                printf(" ");
        }
        printf("\n");
    }
}

void updatePlanetPositions(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    
    initializePlanets(planets);

    printf("Solar System Simulation\n");
    printf("Press Ctrl+C to stop the simulation.\n");
    
    for (int step = 0; step < SIM_STEPS; step++) {
        displaySolarSystem(planets);
        updatePlanetPositions(planets);
        sleep(1);  // Pause for a second to simulate animation
        printf("\033[H\033[J"); // Clear the console (ANSI escape code)
    }

    return 0;
}