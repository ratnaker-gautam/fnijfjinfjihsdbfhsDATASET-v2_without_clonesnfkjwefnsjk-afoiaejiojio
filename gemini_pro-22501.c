//GEMINI-pro DATASET v1.0 Category: Simulation of the Solar System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>

#define NUM_PLANETS 9
#define MAX_PLANET_NAME_LENGTH 20

// Type definitions
typedef struct {
    char name[MAX_PLANET_NAME_LENGTH];
    double mass; // in Earth masses
    double radius; // in Earth radii
    double orbital_period; // in Earth years
    double rotation_period; // in Earth days
} Planet;

typedef struct {
    char name[MAX_PLANET_NAME_LENGTH];
    double mass; // in Earth masses
    double radius; // in Earth radii
    double orbital_period; // in Earth years
    double rotation_period; // in Earth days
    Planet planets[NUM_PLANETS];
} Star;

// Function prototypes
void print_planet(Planet planet);
void print_star(Star star);

// Main function
int main() {
    // Create an array of planets
    Planet planets[] = {
        {"Mercury", 0.055, 0.38, 0.24, 58.6},
        {"Venus", 0.815, 0.95, 0.62, 243},
        {"Earth", 1.0, 1.0, 1.0, 1.0},
        {"Mars", 0.107, 0.53, 1.88, 1.0},
        {"Jupiter", 317.8, 11.2, 11.86, 0.41},
        {"Saturn", 95.2, 9.4, 29.46, 0.44},
        {"Uranus", 14.5, 3.9, 84.01, 0.72},
        {"Neptune", 17.1, 3.8, 164.8, 0.67},
        {"Pluto", 0.002, 0.18, 248.03, 6.39}
    };

    // Create a star
    Star star = {"Sun", 1.0, 1.0, 0.0, 27.3};

    // Print the star
    print_star(star);

    // Print the planets
    for (int i = 0; i < NUM_PLANETS; i++) {
        print_planet(planets[i]);
    }

    return 0;
}

// Function to print a planet
void print_planet(Planet planet) {
    printf("Name: %s\n", planet.name);
    printf("Mass: %.2f Earth masses\n", planet.mass);
    printf("Radius: %.2f Earth radii\n", planet.radius);
    printf("Orbital period: %.2f Earth years\n", planet.orbital_period);
    printf("Rotation period: %.2f Earth days\n\n", planet.rotation_period);
}

// Function to print a star
void print_star(Star star) {
    printf("Name: %s\n", star.name);
    printf("Mass: %.2f Earth masses\n", star.mass);
    printf("Radius: %.2f Earth radii\n", star.radius);
    printf("Orbital period: %.2f Earth years\n", star.orbital_period);
    printf("Rotation period: %.2f Earth days\n\n", star.rotation_period);
}