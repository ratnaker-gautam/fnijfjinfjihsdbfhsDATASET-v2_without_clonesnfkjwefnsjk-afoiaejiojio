//GEMINI-pro DATASET v1.0 Category: Procedural Space Adventure ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Star system struct
typedef struct {
    char name[20];
    int num_planets;
    int num_stars;
} star_system;

// Planet struct
typedef struct {
    char name[20];
    int size; // in Earth diameters
    int population;
    int resources; // 0-100
} planet;

// Generate a random star system
star_system generate_star_system() {
    star_system system;
    strcpy(system.name, "Unnamed");
    system.num_planets = rand() % 10 + 1;
    system.num_stars = rand() % 5 + 1;
    return system;
}

// Generate a random planet
planet generate_planet() {
    planet planet;
    strcpy(planet.name, "Unnamed");
    planet.size = rand() % 10 + 1;
    planet.population = rand() % 1000000000 + 1;
    planet.resources = rand() % 101;
    return planet;
}

// Print star system information
void print_star_system(star_system system) {
    printf("Star System: %s\n", system.name);
    printf("Number of planets: %d\n", system.num_planets);
    printf("Number of stars: %d\n", system.num_stars);
}

// Print planet information
void print_planet(planet planet) {
    printf("Planet: %s\n", planet.name);
    printf("Size: %d Earth diameters\n", planet.size);
    printf("Population: %d\n", planet.population);
    printf("Resources: %d\n", planet.resources);
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Generate a star system
    star_system system = generate_star_system();

    // Generate planets for the star system
    planet planets[system.num_planets];
    for (int i = 0; i < system.num_planets; i++) {
        planets[i] = generate_planet();
    }

    // Print the star system information
    print_star_system(system);

    // Print the planet information
    for (int i = 0; i < system.num_planets; i++) {
        print_planet(planets[i]);
    }

    return 0;
}