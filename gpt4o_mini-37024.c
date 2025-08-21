//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8
#define SUN_SIZE 10
#define SPACE_SIZE 40

typedef struct {
    char name[20];
    float distance; // Distance from the sun
    float speed;    // Speed of orbit
    float angle;    // Current angle in orbit
} Planet;

// Function to initialize planets
void initializePlanets(Planet planets[]) {
    // Initialize each planet with names, distances, speeds and angles.
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance = 15;
    planets[0].speed = 0.1;
    planets[0].angle = 0;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance = 20;
    planets[1].speed = 0.07;
    planets[1].angle = 0;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance = 25;
    planets[2].speed = 0.05;
    planets[2].angle = 0;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance = 30;
    planets[3].speed = 0.03;
    planets[3].angle = 0;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance = 40;
    planets[4].speed = 0.015;
    planets[4].angle = 0;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance = 50;
    planets[5].speed = 0.012;
    planets[5].angle = 0;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance = 60;
    planets[6].speed = 0.008;
    planets[6].angle = 0;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance = 70;
    planets[7].speed = 0.006;
    planets[7].angle = 0;
}

// Function to simulate one time step in the solar system
void simulateSolarSystem(Planet planets[]) {
    int i;
    system("clear"); // Clear the console

    // Draw the sun
    printf("%*s*\n", SPACE_SIZE, " "); // Center sun in space
    for (i = 0; i < SUN_SIZE; i++) {
        printf("%*s*\n", SPACE_SIZE, " "); // Draw sun shape
    }
    printf("%*s*\n", SPACE_SIZE, " "); // Center sun again

    for (i = 0; i < NUM_PLANETS; i++) {
        // Calculate current position of the planet
        float x_pos = planets[i].distance * cos(planets[i].angle);
        float y_pos = planets[i].distance * sin(planets[i].angle);

        // Move the planet in its orbit
        planets[i].angle += planets[i].speed;

        // Draw the planet
        printf("%*s%s (%d, %d)\n", (int)(SPACE_SIZE - planets[i].distance), " ", planets[i].name, (int)x_pos, (int)y_pos);
    }

    printf("\nPress CTRL+C to exit.\n");
    sleep(1); // Wait for a second before the next update
}

// Main function
int main() {
    Planet planets[NUM_PLANETS];

    // Initialize the planets
    initializePlanets(planets);

    // Infinite loop to simulate the solar system
    while (1) {
        simulateSolarSystem(planets);
    }

    return 0;
}