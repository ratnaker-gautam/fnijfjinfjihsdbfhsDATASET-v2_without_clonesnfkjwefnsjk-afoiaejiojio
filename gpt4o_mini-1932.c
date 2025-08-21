//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define SUN_RADIUS 2
#define ORBIT_DISTANCE_FACTOR 10
#define NUM_PLANETS 8

typedef struct {
    char name[20];
    double distance; // Distance from the sun in arbitrary units
    double speed;    // Speed of orbiting
    double angle;    // Current angle in orbital path
} Planet;

void initializePlanets(Planet *planets) {
    // Initializing planet attributes
    strcpy(planets[0].name, "Mercury");
    planets[0].distance = 3 * ORBIT_DISTANCE_FACTOR;
    planets[0].speed = 0.24;

    strcpy(planets[1].name, "Venus");
    planets[1].distance = 6 * ORBIT_DISTANCE_FACTOR;
    planets[1].speed = 0.615;

    strcpy(planets[2].name, "Earth");
    planets[2].distance = 7 * ORBIT_DISTANCE_FACTOR;
    planets[2].speed = 1.0;

    strcpy(planets[3].name, "Mars");
    planets[3].distance = 9 * ORBIT_DISTANCE_FACTOR;
    planets[3].speed = 0.524;

    strcpy(planets[4].name, "Jupiter");
    planets[4].distance = 14 * ORBIT_DISTANCE_FACTOR;
    planets[4].speed = 0.083;

    strcpy(planets[5].name, "Saturn");
    planets[5].distance = 18 * ORBIT_DISTANCE_FACTOR;
    planets[5].speed = 0.034;

    strcpy(planets[6].name, "Uranus");
    planets[6].distance = 23 * ORBIT_DISTANCE_FACTOR;
    planets[6].speed = 0.012;

    strcpy(planets[7].name, "Neptune");
    planets[7].distance = 27 * ORBIT_DISTANCE_FACTOR;
    planets[7].speed = 0.007;
}

void updateOrbits(Planet *planets) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed;
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360; // Reset the angle after a full orbit
        }
    }
}

void drawSolarSystem(Planet *planets) {
    system("clear"); // Clear the console for better visibility
    // Draw sun
    for (int i = 0; i < SUN_RADIUS * 2 + 1; i++) {
        for (int j = 0; j < SUN_RADIUS * 2 + 1; j++) {
            if ((i - SUN_RADIUS) * (i - SUN_RADIUS) + (j - SUN_RADIUS) * (j - SUN_RADIUS) <= SUN_RADIUS * SUN_RADIUS) {
                printf("@"); // Representing sun as '@'
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }

    printf("\n");

    // Draw planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].distance * cos(planets[i].angle * M_PI / 180));
        int y = (int)(planets[i].distance * sin(planets[i].angle * M_PI / 180));
        
        // Offset the drawing area to fit the planets
        int drawX = x + SUN_RADIUS + (NUM_PLANETS * 2);
        int drawY = -y + SUN_RADIUS + (NUM_PLANETS * 2);

        // Draw planet position
        for (int i = 0; i < drawY; i++) {
            if (i == drawY) {
                printf("%*s", drawX, planets[i].name); // Print the planet names
            } else {
                printf("\n");
            }
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);

    while (1) {
        drawSolarSystem(planets);
        updateOrbits(planets);
        usleep(500000); // Simulate time passage (0.5 seconds)
    }

    return 0;
}