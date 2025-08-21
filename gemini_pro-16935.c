//GEMINI-pro DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_PLANETS 100
#define MAX_STARS 1000

// Structures
typedef struct {
    char name[32];
    double distance; // in light years
    int num_stars;
    char *stars[MAX_STARS];
} Planet;

typedef struct {
    char name[32];
    double distance; // in light years
    int num_planets;
    Planet *planets[MAX_PLANETS];
} Star;

// Function prototypes
void print_planet(Planet *planet);
void print_star(Star *star);
double calculate_alien_invasion_probability(Planet *planet);

// Main function
int main() {
    // Create a list of planets
    Planet planets[] = {
        {"Earth", 0.0, 1, {"Sun"}},
        {"Mars", 1.5, 1, {"Sun"}},
        {"Jupiter", 5.2, 1, {"Sun"}},
        {"Saturn", 9.5, 1, {"Sun"}},
        {"Uranus", 19.2, 1, {"Sun"}},
        {"Neptune", 30.1, 1, {"Sun"}},
        {"Pluto", 39.5, 1, {"Sun"}},
        {"Eris", 61.5, 1, {"Sun"}},
        {"Makemake", 63.7, 1, {"Sun"}},
        {"Haumea", 64.4, 1, {"Sun"}},
    };

    // Create a list of stars
    Star stars[] = {
        {"Sun", 0.0, 8, {"Earth", "Mars", "Jupiter", "Saturn", "Uranus", "Neptune", "Pluto", "Eris", "Makemake", "Haumea"}},
        {"Alpha Centauri", 4.3, 3, {"Proxima Centauri", "Alpha Centauri B", "Alpha Centauri C"}},
        {"Sirius", 8.6, 2, {"Sirius A", "Sirius B"}},
        {"Vega", 25.3, 1, {"Vega A"}},
        {"Altair", 16.7, 1, {"Altair A"}},
        {"Polaris", 433.6, 1, {"Polaris A"}},
    };

    // Print the list of planets
    printf("Planets:\n");
    for (int i = 0; i < 10; i++) {
        print_planet(&planets[i]);
    }

    // Print the list of stars
    printf("\nStars:\n");
    for (int i = 0; i < 6; i++) {
        print_star(&stars[i]);
    }

    // Calculate the alien invasion probability for each planet
    printf("\nAlien Invasion Probability:\n");
    for (int i = 0; i < 10; i++) {
        double probability = calculate_alien_invasion_probability(&planets[i]);
        printf("%s: %.2f%%\n", planets[i].name, probability);
    }

    return 0;
}

// Function to print a planet
void print_planet(Planet *planet) {
    printf("  %s (%.2f light years away)", planet->name, planet->distance);
    if (planet->num_stars > 0) {
        printf(", orbits %s", planet->stars[0]);
        for (int i = 1; i < planet->num_stars; i++) {
            printf(" and %s", planet->stars[i]);
        }
    }
    printf("\n");
}

// Function to print a star
void print_star(Star *star) {
    printf("  %s (%.2f light years away)", star->name, star->distance);
    if (star->num_planets > 0) {
        printf(", has %d planets", star->num_planets);
    }
    printf("\n");
}

// Function to calculate the alien invasion probability for a planet
double calculate_alien_invasion_probability(Planet *planet) {
    double probability = 0.0;

    // Check if the planet is in the habitable zone
    if (planet->distance >= 0.5 && planet->distance <= 2.0) {
        probability += 10.0;
    }

    // Check if the planet has a moon
    if (planet->num_stars > 0) {
        probability += 5.0;
    }

    // Check if the planet is in a binary star system
    if (planet->stars[0] != planet->stars[1]) {
        probability += 2.5;
    }

    // Check if the planet is in a star system with other planets
    if (planet->num_stars > 1) {
        probability += 1.0;
    }

    return probability;
}