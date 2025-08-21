//LLAMA2-13B DATASET v1.0 Category: Ebook reader ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>

#define PLANET_COUNT 8
#define MOON_COUNT 19

// Structure to store planet and moon information
typedef struct {
    char name[50];  // Planet or moon name
    float mass;    // Mass in kilograms
    float radius;  // Radius in kilometers
    float temperature;  // Surface temperature in Celsius
    int moons;    // Number of moons
} planet_moon_t;

// Array to store planet and moon information
planet_moon_t planets[PLANET_COUNT] = {
    {"Mercury", 3.3022e23, 2440, -173, 0},
    {"Venus", 4.869e24, 12104, 462, 0},
    {"Earth", 5.97237e24, 6371, 15, 1},
    {"Mars", 6.14185e23, 3396, -125, 2},
    {"Jupiter", 1.89863e27, 71492, -145, 79},
    {"Saturn", 8.29943e26, 71684, -178, 62},
    {"Uranus", 8.68102e25, 25559, -224, 27},
    {"Neptune", 1.02430e26, 24764, -201, 14}
};

// Function to print planet and moon information
void print_planet_moon(planet_moon_t *planet) {
    printf("Planet: %s\n", planet->name);
    printf("Mass: %f kg\n", planet->mass);
    printf("Radius: %f km\n", planet->radius);
    printf("Surface Temperature: %f C\n", planet->temperature);
    printf("Moons: %d\n", planet->moons);
}

// Function to print the list of planets and their moons
void print_planets_moons() {
    int i;
    for (i = 0; i < PLANET_COUNT; i++) {
        print_planet_moon(&planets[i]);
    }
}

// Function to simulate the journey through the solar system
void simulate_journey() {
    int current_planet = 0;
    float current_distance = 0;

    // Start at Earth
    current_planet = 1;
    current_distance = 0;

    // Simulate the journey through the solar system
    while (current_planet < PLANET_COUNT) {
        // Calculate the distance to the next planet
        current_distance = current_distance + (planets[current_planet].radius * 10);

        // Print the current planet and its moons
        print_planet_moon(&planets[current_planet]);

        // Increase the current planet index
        current_planet++;
    }
}

int main() {
    srand(time(NULL));

    // Initialize the current planet and distance
    simulate_journey();

    return 0;
}