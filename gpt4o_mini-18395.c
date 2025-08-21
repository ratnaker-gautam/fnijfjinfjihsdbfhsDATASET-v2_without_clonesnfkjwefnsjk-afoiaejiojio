//GPT-4o-mini DATASET v1.0 Category: Simulation of the Solar System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PLANETS 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    double distance_from_sun; // in million km
    double orbital_period; // in Earth days
    double radius; // in km
    double mass; // in kg
} Planet;

void initialize_planet(Planet* planet, const char* name, double distance, double period, double radius, double mass) {
    strncpy(planet->name, name, NAME_LENGTH);
    planet->distance_from_sun = distance;
    planet->orbital_period = period;
    planet->radius = radius;
    planet->mass = mass;
}

void print_planet_info(const Planet* planet) {
    printf("Planet Name: %s\n", planet->name);
    printf("Distance from Sun: %.2f million km\n", planet->distance_from_sun);
    printf("Orbital Period: %.2f days\n", planet->orbital_period);
    printf("Radius: %.2f km\n", planet->radius);
    printf("Mass: %.2f x 10^24 kg\n", planet->mass / 1e24);
}

void simulate_orbits(Planet* planets, int num_planets) {
    printf("Simulating orbit of planets around the Sun...\n");
    for (int day = 1; day <= 365; day++) {
        printf("Day %d:\n", day);
        for (int i = 0; i < num_planets; i++) {
            double position = (day / planets[i].orbital_period) * 360.0; // Simplified circular orbit
            printf("  %s is at %.2f degrees in its orbit.\n", planets[i].name, position);
        }
        usleep(500000); // Sleep for half a second for simulation effect
    }
}

int main() {
    Planet planets[MAX_PLANETS];
    int num_planets = 0;

    // Configuring planets
    initialize_planet(&planets[num_planets++], "Mercury", 57.91, 88.0, 2439.7, 3.30e23);
    initialize_planet(&planets[num_planets++], "Venus", 108.21, 224.7, 6051.8, 4.87e24);
    initialize_planet(&planets[num_planets++], "Earth", 149.60, 365.2, 6371.0, 5.97e24);
    initialize_planet(&planets[num_planets++], "Mars", 227.92, 687.0, 3389.5, 0.64171e24);
    initialize_planet(&planets[num_planets++], "Jupiter", 778.57, 4331.0, 69911, 1898.0e24);
    initialize_planet(&planets[num_planets++], "Saturn", 1433.53, 10747.0, 58232, 568.0e24);
    initialize_planet(&planets[num_planets++], "Uranus", 2872.46, 30589.0, 25362, 86.8e24);
    initialize_planet(&planets[num_planets++], "Neptune", 4495.06, 59800.0, 24622, 102.0e24);
    
    // Print planet information
    printf("Solar System Planets:\n");
    for (int i = 0; i < num_planets; i++) {
        print_planet_info(&planets[i]);
        printf("\n");
    }

    // Simulate the orbits
    simulate_orbits(planets, num_planets);

    return 0;
}