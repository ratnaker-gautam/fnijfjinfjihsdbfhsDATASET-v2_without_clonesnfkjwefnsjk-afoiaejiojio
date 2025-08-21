//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h> // for sleep function
#include <math.h>

#define PI 3.14159265
#define NUM_PLANETS 8

typedef struct {
    char name[20];
    float distance; // Distance from the sun in millions of km
    float orbitSpeed; // Orbital speed in degrees per day
    float angle; // Current angle in orbit
} Planet;

void initializeSolarSystem(Planet planets[]);
void simulateDay(Planet planets[]);

int main() {
    Planet planets[NUM_PLANETS];
    initializeSolarSystem(planets);
    
    printf("Welcome to the Solar System Simulation!\n");
    
    for (int day = 0; day < 365; day++) {
        printf("\nDay %d:\n", day + 1);
        simulateDay(planets);
        sleep(1); // Pause for a second to simulate time progression
    }

    printf("End of the simulation.\n");
    return 0;
}

void initializeSolarSystem(Planet planets[]) {
    // Initialize each planet with name, distance from sun, orbital speed, and angle
    // Distance is from the sun in millions of km, speed in degrees/day
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 57.91;
    planets[0].orbitSpeed = 88.0 / 365.25 * 360; // orbital period in days
    planets[0].angle = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 108.2;
    planets[1].orbitSpeed = 225.0 / 365.25 * 360; 
    planets[1].angle = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 149.6;
    planets[2].orbitSpeed = 365.0 / 365.25 * 360; 
    planets[2].angle = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 227.9;
    planets[3].orbitSpeed = 687.0 / 365.25 * 360; 
    planets[3].angle = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 778.5;
    planets[4].orbitSpeed = 4331.0 / 365.25 * 360; 
    planets[4].angle = 0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 1433.5;
    planets[5].orbitSpeed = 10747.0 / 365.25 * 360; 
    planets[5].angle = 0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 2872.5;
    planets[6].orbitSpeed = 30589.0 / 365.25 * 360; 
    planets[6].angle = 0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 4495.1;
    planets[7].orbitSpeed = 59800.0 / 365.25 * 360; 
    planets[7].angle = 0;
}

void simulateDay(Planet planets[]) {
    for (int i = 0; i < NUM_PLANETS; i++) {
        planets[i].angle += planets[i].orbitSpeed;

        // Keep the angle within 0-360 degrees
        if (planets[i].angle >= 360) {
            planets[i].angle -= 360;
        }

        float x = planets[i].distance * cos(planets[i].angle * PI / 180);
        float y = planets[i].distance * sin(planets[i].angle * PI / 180);

        printf("Planet %s is at Position(x: %.2f, y: %.2f) in its orbit.\n", 
               planets[i].name, x, y);
    }
}