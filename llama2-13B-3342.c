//LLAMA2-13B DATASET v1.0 Category: Game ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define WINDOW_WIDTH 800
#define WINDOW_HEIGHT 600

// Structure to store information about a single planet
typedef struct {
    char name[50];   // Name of the planet
    int mass;       // Mass of the planet in kilograms
    float temperature; // Surface temperature of the planet in degrees Celsius
    int numberOfMoons; // Number of moons the planet has
} Planet;

// Function to generate a random planet
Planet generateRandomPlanet() {
    // Generate a random name for the planet
    char name[50];
    srand(time(NULL));
    for (int i = 0; i < 50; i++) {
        name[i] = 'a' + (rand() % 26);
    }

    // Generate a random mass for the planet
    int mass = (rand() % 1000) + 1;

    // Generate a random surface temperature for the planet
    float temperature = (rand() % 100) + 10;

    // Generate a random number of moons for the planet
    int numberOfMoons = (rand() % 5) + 1;

    // Create a new planet structure with the generated values
    Planet p = {name, mass, temperature, numberOfMoons};

    return p;
}

// Function to draw a planet and its moons
void drawPlanet(Planet p, int x, int y) {
    // Draw the planet itself
    printf(" drew a planet named %s with mass %d and temperature %f\n", p.name, p.mass, p.temperature);

    // Draw the moons of the planet
    for (int i = 0; i < p.numberOfMoons; i++) {
        int moonX = x + (i % 2) * 50;
        int moonY = y + (i / 2) * 50;
        printf(" drew a moon at (%d, %d)\n", moonX, moonY);
    }
}

int main() {
    // Create a new planet and its moons
    Planet p = generateRandomPlanet();

    // Draw the planet and its moons
    drawPlanet(p, 100, 100);

    return 0;
}