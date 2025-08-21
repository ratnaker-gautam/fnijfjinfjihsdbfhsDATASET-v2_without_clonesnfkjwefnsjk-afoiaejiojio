//Falcon-180B DATASET v1.0 Category: Procedural Space Adventure ; Style: recursive
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of planets and resources
#define MAX_PLANETS 10
#define MAX_RESOURCES 5

typedef struct {
    char name[20];
    int resources[MAX_RESOURCES];
} Planet;

// Function to initialize a planet with random resources
void init_planet(Planet* planet) {
    for (int i = 0; i < MAX_RESOURCES; i++) {
        planet->resources[i] = rand() % 100;
    }
}

// Function to print a planet's information
void print_planet(Planet* planet) {
    printf("Planet: %s\n", planet->name);
    for (int i = 0; i < MAX_RESOURCES; i++) {
        printf("Resource %d: %d\n", i+1, planet->resources[i]);
    }
}

// Recursive function to explore the galaxy
void explore_galaxy(int current_planet, Planet* planets) {
    // Base case: we have explored all planets
    if (current_planet >= MAX_PLANETS) {
        return;
    }

    // Generate a new planet
    Planet new_planet;
    init_planet(&new_planet);

    // Add the new planet to our list
    planets[current_planet] = new_planet;

    // Recursively explore the rest of the galaxy
    explore_galaxy(current_planet + 1, planets);
}

// Main function
int main() {
    // Initialize an empty galaxy
    Planet galaxies[MAX_PLANETS];

    // Explore the galaxy
    explore_galaxy(0, galaxies);

    // Print the information for each planet
    for (int i = 0; i < MAX_PLANETS; i++) {
        print_planet(&galaxies[i]);
    }

    return 0;
}