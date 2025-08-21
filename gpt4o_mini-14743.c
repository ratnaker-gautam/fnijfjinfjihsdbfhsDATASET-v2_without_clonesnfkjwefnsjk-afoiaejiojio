//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

typedef struct {
    char name[20];
    float distance_from_sun; // in million km
    float orbital_period; // in Earth days
    float size; // in km
} Planet;

void initialize_planets(Planet planets[]) {
    // Initialize the planets with their properties
    snprintf(planets[0].name, sizeof(planets[0].name), "Mercury");
    planets[0].distance_from_sun = 57.9;
    planets[0].orbital_period = 88;
    planets[0].size = 4879;

    snprintf(planets[1].name, sizeof(planets[1].name), "Venus");
    planets[1].distance_from_sun = 108.2;
    planets[1].orbital_period = 225;
    planets[1].size = 12104;

    snprintf(planets[2].name, sizeof(planets[2].name), "Earth");
    planets[2].distance_from_sun = 149.6;
    planets[2].orbital_period = 365;
    planets[2].size = 12742;

    snprintf(planets[3].name, sizeof(planets[3].name), "Mars");
    planets[3].distance_from_sun = 227.9;
    planets[3].orbital_period = 687;
    planets[3].size = 6779;

    snprintf(planets[4].name, sizeof(planets[4].name), "Jupiter");
    planets[4].distance_from_sun = 778.5;
    planets[4].orbital_period = 4333;
    planets[4].size = 139820;

    snprintf(planets[5].name, sizeof(planets[5].name), "Saturn");
    planets[5].distance_from_sun = 1427;
    planets[5].orbital_period = 10759;
    planets[5].size = 116460;

    snprintf(planets[6].name, sizeof(planets[6].name), "Uranus");
    planets[6].distance_from_sun = 2871;
    planets[6].orbital_period = 30687;
    planets[6].size = 50724;

    snprintf(planets[7].name, sizeof(planets[7].name), "Neptune");
    planets[7].distance_from_sun = 4497.1;
    planets[7].orbital_period = 60190;
    planets[7].size = 49244;
}

void display_planet_info(Planet planet) {
    printf("Planet: %s\n", planet.name);
    printf(" - Distance from Sun: %.2f million km\n", planet.distance_from_sun);
    printf(" - Orbital Period: %.2f days\n", planet.orbital_period);
    printf(" - Size: %.2f km\n", planet.size);
    printf("\n");
}

void simulate_orbit(Planet planets[]) {
    for (int day = 0; day < 30; day++) { // Simulating 30 days
        printf("Day %d:\n", day + 1);
        for (int i = 0; i < NUM_PLANETS; i++) {
            printf("  %s is orbiting...\n", planets[i].name);
        }
        printf("\n");
        sleep(1); // Pausing for a second for a peaceful experience
    }
}

int main() {
    Planet planets[NUM_PLANETS];

    initialize_planets(planets);

    printf("Welcome to the Solar System Simulation!\n");
    printf("Here is the information about the planets:\n\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        display_planet_info(planets[i]);
    }

    printf("Let's simulate the planets in their orbits for 30 days:\n");
    simulate_orbit(planets);

    printf("Simulation completed. Thank you for participating in this celestial journey!\n");
    return 0;
}