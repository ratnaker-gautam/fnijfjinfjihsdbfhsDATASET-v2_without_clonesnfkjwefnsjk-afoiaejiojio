//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <unistd.h>

#define NUM_PLANETS 8

// Structure for a planet
typedef struct {
    char name[20];
    float distance_from_sun; // in million km
    float radius; // in km
    float orbital_period; // in Earth days
    float speed; // in km/s
} Planet;

// Function to display planet information
void display_planet_info(Planet planet) {
    printf("\nPlanet: %s\n", planet.name);
    printf("  Distance from Sun: %.2f million km\n", planet.distance_from_sun);
    printf("  Radius: %.2f km\n", planet.radius);
    printf("  Orbital Period: %.2f Earth days\n", planet.orbital_period);
    printf("  Speed: %.2f km/s\n", planet.speed);
}

// Function to simulate the orbit of the planets
void simulate_orbit(Planet planets[]) {
    printf("\nSimulating the orbits of the planets...\n");

    for (int day = 1; day <= 365; day++) {
        printf("\n--- Day %d ---\n", day);
        for (int i = 0; i < NUM_PLANETS; i++) {
            // Each planet's position in orbit
            float angle = (2 * M_PI * day) / planets[i].orbital_period;

            // Calculating the actual position (polar coordinates)
            float x = planets[i].distance_from_sun * cos(angle);
            float y = planets[i].distance_from_sun * sin(angle);

            // Displaying the orbiting planet's position
            printf("Planet %s is at position (%.2f, %.2f) millions km from the sun.\n", planets[i].name, x, y);
        }
        usleep(500000); // Sleep for half a second to create the effect of time passing
    }
}

// Main function
int main() {
    Planet planets[NUM_PLANETS] = {
        {"Mercury", 57.91, 2439.7, 88.0, 47.87},
        {"Venus", 108.2, 6051.8, 225.0, 35.02},
        {"Earth", 149.6, 6371.0, 365.0, 29.78},
        {"Mars", 227.9, 3389.5, 687.0, 24.07},
        {"Jupiter", 778.5, 69911.0, 4331.0, 13.07},
        {"Saturn", 1433.5, 58232.0, 10747.0, 9.69},
        {"Uranus", 2872.5, 25362.0, 30589.0, 6.81},
        {"Neptune", 4497.1, 24622.0, 59800.0, 5.43}
    };

    printf("Welcome to the Solar System Simulation!\n");
    printf("=========================================\n");
    printf("Here's some information about each planet:\n");

    for (int i = 0; i < NUM_PLANETS; i++) {
        display_planet_info(planets[i]);
    }

    simulate_orbit(planets);

    printf("\nSimulation complete! Thank you for traveling through the Solar System!\n");
    return 0;
}