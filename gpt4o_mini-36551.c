//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: complex
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define PI 3.14159265

typedef struct {
    char name[20];
    float distance; // Distance from the sun in millions of km
    float radius;   // Radius in km
    float speed;    // Speed in km/s
} Planet;

void initializePlanets(Planet planets[]) {
    // Initialize planet properties (name, distance, radius, speed)
    sprintf(planets[0].name, "Mercury");
    planets[0].distance = 57.91;
    planets[0].radius = 2439.7;
    planets[0].speed = 47.87;

    sprintf(planets[1].name, "Venus");
    planets[1].distance = 108.2;
    planets[1].radius = 6051.8;
    planets[1].speed = 35.02;

    sprintf(planets[2].name, "Earth");
    planets[2].distance = 149.6;
    planets[2].radius = 6371;
    planets[2].speed = 29.78;

    sprintf(planets[3].name, "Mars");
    planets[3].distance = 227.9;
    planets[3].radius = 3389.5;
    planets[3].speed = 24.07;

    sprintf(planets[4].name, "Jupiter");
    planets[4].distance = 778.5;
    planets[4].radius = 69911;
    planets[4].speed = 13.07;

    sprintf(planets[5].name, "Saturn");
    planets[5].distance = 1433.5;
    planets[5].radius = 58232;
    planets[5].speed = 9.69;

    sprintf(planets[6].name, "Uranus");
    planets[6].distance = 2872.5;
    planets[6].radius = 25362;
    planets[6].speed = 6.81;

    sprintf(planets[7].name, "Neptune");
    planets[7].distance = 4495.1;
    planets[7].radius = 24622;
    planets[7].speed = 5.43;
}

void displayPlanets(Planet planets[]) {
    printf("Planets in the Solar System:\n");
    printf("-----------------------------------------------------------\n");
    printf("%-10s %-15s %-10s %-10s\n", "Name", "Distance (M km)", "Radius (km)", "Speed (km/s)");
    printf("-----------------------------------------------------------\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("%-10s %-15.2f %-10.1f %-10.2f\n", planets[i].name, planets[i].distance, planets[i].radius, planets[i].speed);
    }
    printf("-----------------------------------------------------------\n\n");
}

void simulateOrbitalMotion(Planet planets[]) {
    printf("Simulating the orbital motion of the planets...\n");
    printf("Press Ctrl+C to stop the simulation.\n");

    float angle[NUM_PLANETS] = {0};

    while (1) {
        for (int i = 0; i < NUM_PLANETS; i++) {
            angle[i] += (planets[i].speed / 3600) * (1.0 / planets[i].distance); // Update angle based on speed and distance
            float x = planets[i].distance * cos(angle[i] * PI / 180);
            float y = planets[i].distance * sin(angle[i] * PI / 180);

            // Display the current position of the planet
            printf("%s is at position (%.2f, %.2f) in the solar system.\n", planets[i].name, x, y);
            usleep(500000); // Pause for 0.5 seconds
        }
        printf("\033[H\033[J"); // Clear screen
    }
}

int main() {
    Planet planets[NUM_PLANETS];
    initializePlanets(planets);
    displayPlanets(planets);
    simulateOrbitalMotion(planets);

    return 0;
}