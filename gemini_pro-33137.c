//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the number of planets in the solar system
#define NUM_PLANETS 5

// Define the maximum length of a planet name
#define MAX_NAME_LENGTH 20

// Define the structure of a planet
typedef struct planet {
    char name[MAX_NAME_LENGTH];
    double distance_from_sun;  // in AU
    double mass;  // in Earth masses
    double radius;  // in Earth radii
    int num_moons;
} planet_t;

// Define the structure of the solar system
typedef struct solar_system {
    planet_t planets[NUM_PLANETS];
} solar_system_t;

// Function to generate a random solar system
solar_system_t generate_solar_system() {
    solar_system_t solar_system;

    // Generate a random name for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        // Generate a random string of characters for the planet's name
        for (int j = 0; j < MAX_NAME_LENGTH; j++) {
            solar_system.planets[i].name[j] = 'a' + rand() % 26;
        }
        // Terminate the string with a null character
        solar_system.planets[i].name[MAX_NAME_LENGTH - 1] = '\0';
    }

    // Generate a random distance from the sun for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system.planets[i].distance_from_sun = (rand() % 100) / 10.0;
    }

    // Generate a random mass for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system.planets[i].mass = (rand() % 100) / 10.0;
    }

    // Generate a random radius for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system.planets[i].radius = (rand() % 100) / 10.0;
    }

    // Generate a random number of moons for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        solar_system.planets[i].num_moons = rand() % 10;
    }

    return solar_system;
}

// Function to print the solar system
void print_solar_system(solar_system_t solar_system) {
    // Print the name of each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Planet %d: %s\n", i + 1, solar_system.planets[i].name);
    }

    // Print the distance from the sun for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Distance from the sun: %.2f AU\n", solar_system.planets[i].distance_from_sun);
    }

    // Print the mass for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Mass: %.2f Earth masses\n", solar_system.planets[i].mass);
    }

    // Print the radius for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Radius: %.2f Earth radii\n", solar_system.planets[i].radius);
    }

    // Print the number of moons for each planet
    for (int i = 0; i < NUM_PLANETS; i++) {
        printf("Number of moons: %d\n", solar_system.planets[i].num_moons);
    }
}

// Function to find the most massive planet in the solar system
planet_t find_most_massive_planet(solar_system_t solar_system) {
    planet_t most_massive_planet = solar_system.planets[0];

    for (int i = 1; i < NUM_PLANETS; i++) {
        if (solar_system.planets[i].mass > most_massive_planet.mass) {
            most_massive_planet = solar_system.planets[i];
        }
    }

    return most_massive_planet;
}

// Function to find the planet with the most moons in the solar system
planet_t find_planet_with_most_moons(solar_system_t solar_system) {
    planet_t planet_with_most_moons = solar_system.planets[0];

    for (int i = 1; i < NUM_PLANETS; i++) {
        if (solar_system.planets[i].num_moons > planet_with_most_moons.num_moons) {
            planet_with_most_moons = solar_system.planets[i];
        }
    }

    return planet_with_most_moons;
}

int main() {
    // Generate a random solar system
    solar_system_t solar_system = generate_solar_system();

    // Print the solar system
    print_solar_system(solar_system);

    // Find the most massive planet in the solar system
    planet_t most_massive_planet = find_most_massive_planet(solar_system);

    // Print the most massive planet
    printf("Most massive planet: %s\n", most_massive_planet.name);

    // Find the planet with the most moons in the solar system
    planet_t planet_with_most_moons = find_planet_with_most_moons(solar_system);

    // Print the planet with the most moons
    printf("Planet with the most moons: %s\n", planet_with_most_moons.name);

    return 0;
}