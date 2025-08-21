//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define ORBIT_RADIUS_MULTIPLIER 5

typedef struct {
    char name[20];
    double orbitRadius; // in arbitrary units
    double angle;       // Current angle in radians
} Planet;

void initializePlanets(Planet planets[]) {
    const char* names[NUM_PLANETS] = {
        "Mercury", "Venus", "Earth", "Mars", 
        "Jupiter", "Saturn", "Uranus", "Neptune"
    };
    double orbitRadii[NUM_PLANETS] = {
        1, 1.5, 2, 2.5,
        4, 5, 6, 7
    };

    for (int i = 0; i < NUM_PLANETS; i++) {
        snprintf(planets[i].name, sizeof(planets[i].name), "%s", names[i]);
        planets[i].orbitRadius = orbitRadii[i] * ORBIT_RADIUS_MULTIPLIER;
        planets[i].angle = 0;
    }
}

void updatePlanets(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += (i + 1) * 0.1; // Different speeds for each planet
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI; // Wrap around
        }
    }
}

void displayOrbit(const Planet planets[]) {
    system("clear"); // Clear the console screen
    printf("Solar System Simulation\n");
    printf("========================\n");
    for (int i = 0; i < NUM_PLANETS; i++) {
        double x = planets[i].orbitRadius * cos(planets[i].angle);
        double y = planets[i].orbitRadius * sin(planets[i].angle);
        printf("%s: (%.2f, %.2f) [Radius: %.2f]\n", 
            planets[i].name, x, y, planets[i].orbitRadius);
    }
    printf("========================\n");
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        displayOrbit(planets);
        updatePlanets(planets);
        sleep(1); // Simulate time delay for better viewing
    }

    return 0;
}