//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_RADIUS 3
#define SPACE_SIZE 40

typedef struct {
    char name[10];
    float distance; // Distance from the sun
    float angle;    // Current angle of orbit
    float speed;    // Speed of orbit
    char orbit_char; // Character to represent the planet
} Planet;

void initializePlanets(Planet planets[]) {
    sprintf(planets[0].name, "Mercury"); planets[0].distance = 5;  planets[0].speed = 0.24; planets[0].orbit_char = 'M';
    sprintf(planets[1].name, "Venus");   planets[1].distance = 8;  planets[1].speed = 0.615; planets[1].orbit_char = 'V';
    sprintf(planets[2].name, "Earth");   planets[2].distance = 10; planets[2].speed = 1.0;  planets[2].orbit_char = 'E';
    sprintf(planets[3].name, "Mars");    planets[3].distance = 15; planets[3].speed = 0.524; planets[3].orbit_char = 'A';
    sprintf(planets[4].name, "Jupiter"); planets[4].distance = 25; planets[4].speed = 0.083; planets[4].orbit_char = 'J';
    sprintf(planets[5].name, "Saturn");  planets[5].distance = 30; planets[5].speed = 0.034; planets[5].orbit_char = 'S';
    sprintf(planets[6].name, "Uranus");  planets[6].distance = 35; planets[6].speed = 0.012; planets[6].orbit_char = 'U';
    sprintf(planets[7].name, "Neptune"); planets[7].distance = 40; planets[7].speed = 0.006; planets[7].orbit_char = 'N';
}

void drawSolarSystem(Planet planets[]) {
    // Clear the screen
    printf("\033[H\033[J");
    
    // Draw Sun
    for (int y = -SUN_RADIUS; y <= SUN_RADIUS; y++) {
        for (int x = -SUN_RADIUS; x <= SUN_RADIUS; x++) {
            if (x * x + y * y <= SUN_RADIUS * SUN_RADIUS) {
                printf(" * ");
            } else {
                printf("   ");
            }
        }
        printf("\n");
    }
    
    // Draw planets in their orbits
    for (int i = 0; i < NUM_PLANETS; i++) {
        int x = (int)(planets[i].distance * cos(planets[i].angle));
        int y = (int)(planets[i].distance * sin(planets[i].angle));
        
        // Centers the output
        x += SPACE_SIZE / 2;
        y += SPACE_SIZE / 2;

        if (x >= 0 && x < SPACE_SIZE && y >= 0 && y < SPACE_SIZE) {
            printf("\033[%d;%dH%c", y, x, planets[i].orbit_char);
        }
    }
    printf("\n");
}

void updateOrbits(Planet planets[], float time) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].speed * time;
        if (planets[i].angle > 2 * M_PI) {
            planets[i].angle -= 2 * M_PI;
        }
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    
    while (1) {
        drawSolarSystem(planets);
        updateOrbits(planets, 0.1);
        usleep(100000); // Sleep for a while to slow down the simulation
    }

    return 0;
}